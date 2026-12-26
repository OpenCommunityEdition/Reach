/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_parse.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "interfacelib\debug_menu_create_zone_set.h"
#include "interfacelib\debug_menu_error_geometry_settings.h"
#include "interfacelib\debug_menu_saved_film_marker_goto.h"
#include "omaha\cseries\cseries.h"
#include "omaha\hs\hs.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\interface\debug_menu\debug_menu_item_hs_command.h"
#include "omaha\interface\debug_menu\debug_menu_item_type.h"
#include "omaha\interface\debug_menu\debug_menu_tag_browser.h"
#include "omaha\interface\debug_menu\debug_menu_zone_sets.h"

#include "omaha\math\real_math.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_parse.cpp"

/* ---------- constants */

#define DEBUG_MENU_NEW(type) new (debug_menu_malloc(sizeof(type))) type
#define DEBUG_MENU_UNREACHABLE(line) halt_tag_debug_untracked_jul_11_2011(line, "unreachable")

/* ---------- definitions */

/* ---------- prototypes */

long find_hs_global_by_name(char const * hs_global_name, bool * determinize);

/* ---------- globals */

char const * g_token_names[k_token_count] =
{
    "none", "min", "max", "inc", "menu", "zone_set_menu", "create_zone_set_menu",
    "error_geometry_settings_menu", "saved_film_marker_goto_menu", "scenario_loader",
    "object_dropper", "item", "caption", "name", "variable", "color", "type",
    "global", "command", "\r\n", "\n\r", "\r", "\n"
};

static s_parser_state g_parser_state;

/* ---------- public code */

void debug_menu_parse(c_debug_menu * root_menu, char const * file_name)
{
    assert_tag_debug_untracked_jul_11_2011(1069, file_name != NULL);
    assert_tag_debug_untracked_jul_11_2011(1070, root_menu != NULL);

    char error_buffer[1024];
    FILE * menu_file = fopen(file_name, "rt");
    if (menu_file)
    {
        long line_count = 1;
        long character = fgetc(menu_file);
        debug_menu_build_recursive(menu_file, character, root_menu, &line_count, error_buffer, sizeof(error_buffer));
        fclose(menu_file);
    }
}

/* ---------- private code */

#define PARSE_ERROR(message) do { error = (message); goto parse_failure; } while (0)
#define PARSE_CHECK(expression) do { if (!(expression)) PARSE_ERROR(#expression); } while (0)

char const * debug_menu_build_recursive(
    FILE * menu_file,
    long & character,
    c_debug_menu * menu,
    long * line_count,
    char * error_buffer,
    long error_buffer_size)
{
    char const * error_text = NULL;
    char const * error = NULL;
    char error_message[1024];
    c_static_stack<e_parse_state, 10> parse_stack;
    parse_stack.push_back(_parse_state_none);
    g_parser_state.reset();

    assert_tag_debug_untracked_jul_11_2011(250, menu_file != NULL);
    assert_tag_debug_untracked_jul_11_2011(251, menu != NULL);
    assert_tag_debug_untracked_jul_11_2011(252, line_count != NULL);
    assert_tag_debug_untracked_jul_11_2011(253, error_buffer != NULL);

    while (character && character != EOF && !error_text)
    {
        long advance_distance = 0;
        e_parse_action action = _parse_action_none;
        if (debug_menu_memory_available() < k_debug_menu_reserved_size)
        {
            PARSE_ERROR("out of memory, please make your debug menu smaller");
        }

        if (*parse_stack.get_top() == _parse_state_reading_number)
        {
            if (IN_RANGE_INCLUSIVE(character, '0', '9') || character == '.')
            {
                assert_tag_debug_untracked_jul_11_2011(270, VALID_INDEX(g_parser_state.m_number_buffer_index, NUMBEROF(g_parser_state.m_number_buffer)));
                g_parser_state.m_number_buffer[g_parser_state.m_number_buffer_index] = static_cast<char>(character);
                g_parser_state.m_number_buffer_index++;
                action = _parse_action_advance;
                advance_distance = 1;
            }
            else
            {
                debug_menu_store_number_property(&parse_stack);
                if (character)
                {
                    character = fgetc(menu_file);
                }
            }
        }

        if (*parse_stack.get_top() == _parse_state_reading_number)
        {
            // The current digit has already been consumed.
        }
        else if (*parse_stack.get_top() == _parse_state_reading_escape)
        {
            parse_stack.pop();
            PARSE_CHECK(*parse_stack.get_top()==_parse_state_reading_string);
            PARSE_CHECK(VALID_INDEX(g_parser_state.m_string_buffer_index, s_parser_state::k_string_length));
            g_parser_state.m_string_buffer[g_parser_state.m_string_buffer_index] = static_cast<char>(character);
            g_parser_state.m_string_buffer_index++;
            action = _parse_action_advance;
            advance_distance = 1;
        }
        else if (*parse_stack.get_top() == _parse_state_reading_string && character != '"')
        {
            if (character == '\\')
            {
                if (*parse_stack.get_top() != _parse_state_reading_string)
                {
                    PARSE_ERROR("can not use escape sequences outside of string declaration");
                }
                else
                {
                    parse_stack.push_back(_parse_state_reading_escape);
                }
            }
            else
            {
                PARSE_CHECK(VALID_INDEX(g_parser_state.m_string_buffer_index, s_parser_state::k_string_length));
                g_parser_state.m_string_buffer[g_parser_state.m_string_buffer_index] = static_cast<char>(character);
                g_parser_state.m_string_buffer_index++;
            }
            action = _parse_action_advance;
            advance_distance = 1;
        }
        else if (IN_RANGE_INCLUSIVE(character, '0', '9'))
        {
            if (*parse_stack.get_top() == _parse_state_reading_property_found_eqauls)
            {
                parse_stack.push_back(_parse_state_reading_number);
                g_parser_state.m_number_buffer_index = 0;
                g_parser_state.m_number_buffer[g_parser_state.m_number_buffer_index] = static_cast<char>(character);
                g_parser_state.m_number_buffer_index++;
                action = _parse_action_advance;
                advance_distance = 1;
            }
            else
            {
                PARSE_ERROR("losse number not assigned to property");
            }
        }
        else
        {
            switch (character)
            {
            case ' ':
            case '\t':
            case '\xCD':
                action = _parse_action_advance;
                advance_distance = 1;
                break;

            case '<':
                action = _parse_action_advance;
                advance_distance = 1;
                if (*parse_stack.get_top() != _parse_state_none)
                {
                    PARSE_ERROR("unexpected symbol less than");
                }
                else
                {
                    parse_stack.push_back(_parse_state_reading_tag);
                    g_parser_state.reset();
                }
                break;

            case '>':
                action = _parse_action_advance;
                advance_distance = 1;
                if (*parse_stack.get_top() == _parse_state_reading_open_tag)
                {
                    parse_stack.pop();
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.pop();

                    if (g_parser_state.m_property_owner == _property_owner_menu ||
                        g_parser_state.m_property_owner == _property_owner_zone_set_menu ||
                        g_parser_state.m_property_owner == _property_owner_create_zone_set_menu ||
                        g_parser_state.m_property_owner == _property_owner_error_geometry_settings_menu ||
                        g_parser_state.m_property_owner == _property_owner_saved_film_marker_goto_menu ||
                        g_parser_state.m_property_owner == _property_owner_scenario_loader ||
                        g_parser_state.m_property_owner == _property_owner_object_dropper)
                    {
                        csstrnzcpy(error_message, "", sizeof(error_message));
                        c_debug_menu * child_menu = debug_menu_build_menu(g_parser_state.m_property_owner, menu, error_message, sizeof(error_message));
                        if (child_menu)
                        {
                            action = _parse_action_recurse;
                            character = fgetc(menu_file);
                            char const * child_error = debug_menu_build_recursive(menu_file, character, child_menu, line_count, error_buffer, error_buffer_size);
                            if (child_error)
                            {
                                return child_error;
                            }
                        }
                        else
                        {
                            PARSE_ERROR(error_message);
                        }
                    }
                    else
                    {
                        if (debug_menu_build_item(menu, error_message, sizeof(error_message)))
                        {
                            PARSE_ERROR(error_message);
                        }
                    }
                }
                else if (*parse_stack.get_top() == _parse_state_reading_close_tag)
                {
                    parse_stack.pop();
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.pop();
                    character = fgetc(menu_file);
                    return error_text;
                }
                else
                {
                    PARSE_ERROR("unexpected symbol greater than");
                }
                break;

            case '/':
                action = _parse_action_advance;
                advance_distance = 1;
                if (*parse_stack.get_top() != _parse_state_reading_tag)
                {
                    PARSE_ERROR("unexpected symbol back slash");
                }
                else
                {
                    parse_stack.push_back(_parse_state_reading_close_tag);
                }
                break;

            case '\\':
                PARSE_ERROR("can not use escape sequences outside of string declaration");
                break;

            case '=':
                action = _parse_action_advance;
                advance_distance = 1;
                if (*parse_stack.get_top() != _parse_state_reading_property)
                {
                    PARSE_ERROR("= sign expected");
                }
                else
                {
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_property);
                    parse_stack.push_back(_parse_state_reading_property_found_eqauls);
                }
                break;

            case '"':
                switch (*parse_stack.get_top())
                {
                case _parse_state_reading_string:
                    action = _parse_action_advance;
                    advance_distance = 1;
                    debug_menu_store_string_property(&parse_stack);
                    break;
                case _parse_state_reading_property_found_eqauls:
                    action = _parse_action_advance;
                    advance_distance = 1;
                    g_parser_state.m_string_buffer_index = 0;
                    parse_stack.push_back(_parse_state_reading_string);
                    break;
                default:
                    PARSE_ERROR("unexpected symbol \"");
                    break;
                }
                break;

            case '-':
            case '.':
                if (*parse_stack.get_top() == _parse_state_reading_property_found_eqauls)
                {
                    parse_stack.push_back(_parse_state_reading_number);
                    g_parser_state.m_number_buffer_index = 0;
                    g_parser_state.m_number_buffer[g_parser_state.m_number_buffer_index] = static_cast<char>(character);
                    g_parser_state.m_number_buffer_index++;
                    action = _parse_action_advance;
                    advance_distance = 1;
                }
                else
                {
                    PARSE_ERROR("losse number not assigned to property");
                }
                break;
            }
        }

        if (action == _parse_action_none)
        {
            e_tokens token = _token_none;
            char token_buffer[1024];
            long maximum_token_name_length = 0;
            for (long token_index = 0; token_index < k_token_count; token_index++)
            {
                long token_name_length = strlen(g_token_names[token_index]);
                maximum_token_name_length = MAX(token_name_length, maximum_token_name_length);
            }
            assert_tag_debug_untracked_jul_11_2011(517, maximum_token_name_length+1 < NUMBEROF(token_buffer));
            debug_menu_look_ahead_read_token(menu_file, character, token_buffer, maximum_token_name_length + 1);

            for (long token_index = 0; token_index < k_token_count; token_index++)
            {
                if (string_in_string_case_insensitive(token_buffer, g_token_names[token_index]))
                {
                    token = static_cast<e_tokens>(token_index);
                    advance_distance = strlen(g_token_names[token_index]);
                    action = _parse_action_advance;
                    break;
                }
            }

            switch (token)
            {
            case _token_menu:
                if (*parse_stack.get_top() != _parse_state_reading_close_tag)
                {
                    g_parser_state.m_property_owner = _property_owner_menu;
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.push_back(_parse_state_reading_open_tag);
                }
                break;
            case _token_zone_set_menu:
                if (*parse_stack.get_top() != _parse_state_reading_close_tag)
                {
                    g_parser_state.m_property_owner = _property_owner_zone_set_menu;
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.push_back(_parse_state_reading_open_tag);
                }
                break;
            case _token_create_zone_set_menu:
                if (*parse_stack.get_top() != _parse_state_reading_close_tag)
                {
                    g_parser_state.m_property_owner = _property_owner_create_zone_set_menu;
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.push_back(_parse_state_reading_open_tag);
                }
                break;
            case _token_error_geometry_settings_menu:
                if (*parse_stack.get_top() != _parse_state_reading_close_tag)
                {
                    g_parser_state.m_property_owner = _property_owner_error_geometry_settings_menu;
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.push_back(_parse_state_reading_open_tag);
                }
                break;
            case _token_saved_film_marker_goto_menu:
                if (*parse_stack.get_top() != _parse_state_reading_close_tag)
                {
                    g_parser_state.m_property_owner = _property_owner_saved_film_marker_goto_menu;
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.push_back(_parse_state_reading_open_tag);
                }
                break;
            case _token_scenario_loader:
                if (*parse_stack.get_top() != _parse_state_reading_close_tag)
                {
                    g_parser_state.m_property_owner = _property_owner_scenario_loader;
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.push_back(_parse_state_reading_open_tag);
                }
                break;
            case _token_object_dropper:
                if (*parse_stack.get_top() != _parse_state_reading_close_tag)
                {
                    g_parser_state.m_property_owner = _property_owner_object_dropper;
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                    parse_stack.push_back(_parse_state_reading_open_tag);
                }
                break;
            case _token_item:
                g_parser_state.m_property_owner = _property_owner_item;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_tag);
                parse_stack.push_back(_parse_state_reading_open_tag);
                break;

            case _token_caption:
                g_parser_state.m_property = _property_caption;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                parse_stack.push_back(_parse_state_reading_property);
                break;
            case _token_name:
                g_parser_state.m_property = _property_name;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                parse_stack.push_back(_parse_state_reading_property);
                break;
            case _token_type:
                g_parser_state.m_property = _property_type;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                parse_stack.push_back(_parse_state_reading_property);
                break;
            case _token_global:
            case _token_command:
                if (*parse_stack.get_top() == _parse_state_reading_property_found_eqauls)
                {
                    g_parser_state.m_has_type = true;
                    g_parser_state.m_type = token_to_item_type(token);
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_property_found_eqauls);
                    parse_stack.pop();
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_property);
                    parse_stack.pop();
                    PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                }
                else
                {
                    PARSE_ERROR("unexpected token \"global\"");
                }
                break;

            case _token_variable:
                g_parser_state.m_property = _property_variable;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                parse_stack.push_back(_parse_state_reading_property);
                break;
            case _token_color:
                g_parser_state.m_property = _property_color;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                parse_stack.push_back(_parse_state_reading_property);
                break;
            case _token_min:
                g_parser_state.m_property = _property_min;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                parse_stack.push_back(_parse_state_reading_property);
                break;
            case _token_max:
                g_parser_state.m_property = _property_max;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                parse_stack.push_back(_parse_state_reading_property);
                break;
            case _token_inc:
                g_parser_state.m_property = _property_inc;
                PARSE_CHECK(*parse_stack.get_top() == _parse_state_reading_open_tag);
                parse_stack.push_back(_parse_state_reading_property);
                break;
            case _token_crlf:
            case _token_lfcr:
            case _token_cr:
            case _token_lf:
                (*line_count)++;
                break;
            }
        }

        switch (action)
        {
        case _parse_action_advance:
            assert_tag_debug_untracked_jul_11_2011(686, advance_distance != 0);
            while (advance_distance > 0)
            {
                character = fgetc(menu_file);
                advance_distance--;
            }
            break;
        case _parse_action_none:
            PARSE_ERROR("unexpected token");
            break;
        case _parse_action_recurse:
            break;
        default:
            DEBUG_MENU_UNREACHABLE(703);
            break;
        }

    parse_failure:
        if (error)
        {
            csnzprintf(error_buffer, error_buffer_size, "ln %d: %s", *line_count, error);
            error_text = error_buffer;
            debug_menu_display_error(error_buffer, true);
        }
    }
    return error_text;
}

#undef PARSE_CHECK
#undef PARSE_ERROR

void s_parser_state::reset(void)
{
    m_has_name = false;
    m_has_color = false;
    m_has_variable = false;
    m_has_caption = false;
    m_has_min = false;
    m_has_max = false;
    m_has_inc = false;
    m_has_type = false;
    m_property = _property_none;
    m_property_owner = _property_owner_none;
}

void debug_menu_look_ahead_read_token(FILE * menu_file, long character, char * token_buffer, long token_buffer_count)
{
    long file_position = ftell(menu_file);
    token_buffer[0] = static_cast<char>(character);
    long characters_read = fread(token_buffer + 1, 1, token_buffer_count - 1, menu_file);
    fseek(menu_file, file_position, SEEK_SET);
    assert_tag_debug_untracked_jul_11_2011(732, IN_RANGE_INCLUSIVE(characters_read, 0, token_buffer_count-1));
    token_buffer[CEILING(characters_read + 1, token_buffer_count - 1)] = 0;
}

void debug_menu_display_error(char const * message, bool critical)
{
    generate_event(critical ? _event_critical : _event_warning, "%s: %s", critical ? "DEBUG_MENU_ERROR" : "DEBUG_MENU_WARNING", message);
}

void debug_menu_store_string_property(c_static_stack<e_parse_state, 10> * parse_stack)
{
    assert_tag_debug_untracked_jul_11_2011(751, *parse_stack->get_top() == _parse_state_reading_string);
    parse_stack->pop();
    assert_tag_debug_untracked_jul_11_2011(753, *parse_stack->get_top() == _parse_state_reading_property_found_eqauls);
    parse_stack->pop();
    assert_tag_debug_untracked_jul_11_2011(755, *parse_stack->get_top() == _parse_state_reading_property);
    parse_stack->pop();
    assert_tag_debug_untracked_jul_11_2011(757, *parse_stack->get_top() == _parse_state_reading_open_tag);

    assert_tag_debug_untracked_jul_11_2011(759, VALID_INDEX(g_parser_state.m_string_buffer_index, s_parser_state::k_string_length));
    g_parser_state.m_string_buffer[g_parser_state.m_string_buffer_index] = 0;
    switch (g_parser_state.m_property)
    {
    case _property_color:
        g_parser_state.m_has_color = true;
        csstrnzcpy(g_parser_state.m_color, g_parser_state.m_string_buffer, s_parser_state::k_string_length);
        break;
    case _property_caption:
        g_parser_state.m_has_caption = true;
        csstrnzcpy(g_parser_state.m_caption, g_parser_state.m_string_buffer, s_parser_state::k_string_length);
        break;
    case _property_name:
        g_parser_state.m_has_name = true;
        csstrnzcpy(g_parser_state.m_name, g_parser_state.m_string_buffer, s_parser_state::k_string_length);
        break;
    case _property_variable:
        g_parser_state.m_has_variable = true;
        csstrnzcpy(g_parser_state.m_variable, g_parser_state.m_string_buffer, s_parser_state::k_string_length);
        break;
    }
    g_parser_state.m_property = _property_none;
}

void debug_menu_store_number_property(c_static_stack<e_parse_state, 10> * parse_stack)
{
    assert_tag_debug_untracked_jul_11_2011(789, *parse_stack->get_top() == _parse_state_reading_number);
    parse_stack->pop();
    assert_tag_debug_untracked_jul_11_2011(791, *parse_stack->get_top() == _parse_state_reading_property_found_eqauls);
    parse_stack->pop();
    assert_tag_debug_untracked_jul_11_2011(793, *parse_stack->get_top() == _parse_state_reading_property);
    parse_stack->pop();
    assert_tag_debug_untracked_jul_11_2011(795, *parse_stack->get_top() == _parse_state_reading_open_tag);

    assert_tag_debug_untracked_jul_11_2011(797, VALID_INDEX(g_parser_state.m_number_buffer_index, s_parser_state::k_string_length));
    g_parser_state.m_number_buffer[g_parser_state.m_number_buffer_index] = 0;
    switch (g_parser_state.m_property)
    {
    case _property_inc:
        g_parser_state.m_has_inc = true;
        g_parser_state.m_inc = static_cast<float>(atof(g_parser_state.m_number_buffer));
        break;
    case _property_min:
        g_parser_state.m_has_min = true;
        g_parser_state.m_min = static_cast<float>(atof(g_parser_state.m_number_buffer));
        break;
    case _property_max:
        g_parser_state.m_has_max = true;
        g_parser_state.m_max = static_cast<float>(atof(g_parser_state.m_number_buffer));
        break;
    }
    g_parser_state.m_property = _property_none;
}

e_item_types token_to_item_type(e_tokens token)
{
    e_item_types type = _item_type_none;
    switch (token)
    {
    case _token_global:
        type = _item_type_global;
        break;
    case _token_command:
        type = _item_type_command;
        break;
    default:
        DEBUG_MENU_UNREACHABLE(835);
        break;
    }
    return type;
}

char const * debug_menu_build_item(c_debug_menu * menu, char * error_buffer, long error_buffer_size)
{
    char const * error = NULL;
    if (g_parser_state.m_has_type)
    {
        switch (g_parser_state.m_type)
        {
        case _item_type_global:
            error = debug_menu_build_item_hs_variable_global(menu, error_buffer, error_buffer_size);
            break;
        case _item_type_command:
            error = debug_menu_build_item_command(menu, error_buffer, error_buffer_size);
            break;
        default:
            DEBUG_MENU_UNREACHABLE(961);
            break;
        }
    }
    else
    {
        csnzprintf(error_buffer, error_buffer_size, "menu items must supply a type");
        error = error_buffer;
    }
    return error;
}

char const * debug_menu_build_item_hs_variable_global(c_debug_menu * menu, char * error_buffer, long error_buffer_size)
{
    char const * error = NULL;
    if (g_parser_state.m_has_variable)
    {
        char const * variable = g_parser_state.m_variable;
        char const * name = g_parser_state.m_has_name ? g_parser_state.m_name : variable;
        c_debug_menu_item * item = NULL;
        short increment = static_cast<short>(g_parser_state.m_has_inc ? g_parser_state.m_inc : 1.0f);
        e_hs_type type = _hs_unparsed;
        long global_index = find_hs_global_by_name(variable, NULL);
        if (global_index != NONE && hs_external_globals[global_index]->pointer)
        {
            type = hs_external_globals[global_index]->type;
        }

        switch (type)
        {
        case _hs_type_boolean:
            item = DEBUG_MENU_NEW(c_debug_menu_item_type_bool)(menu, name, false, variable, NULL);
            break;
        case _hs_type_real:
            item = DEBUG_MENU_NEW(c_debug_menu_item_type_real)(menu, name, false, variable,
                g_parser_state.m_has_min ? g_parser_state.m_min : k_real_min,
                g_parser_state.m_has_max ? g_parser_state.m_max : k_real_max,
                static_cast<float>(g_parser_state.m_has_inc ? g_parser_state.m_inc : 0.1));
            break;
        case _hs_type_short_integer:
            item = DEBUG_MENU_NEW(c_debug_menu_item_type_short)(menu, name, false, variable,
                static_cast<short>(g_parser_state.m_has_min ? g_parser_state.m_min : SHRT_MIN + 1),
                static_cast<short>(g_parser_state.m_has_max ? g_parser_state.m_max : SHRT_MAX - 1),
                increment);
            break;
        case _hs_type_long_integer:
            item = DEBUG_MENU_NEW(c_debug_menu_item_type_long)(menu, name, false, variable,
                g_parser_state.m_has_min ? static_cast<long>(g_parser_state.m_min) : LONG_MIN + 1,
                g_parser_state.m_has_max ? static_cast<long>(g_parser_state.m_max) : LONG_MAX - 1,
                increment);
            break;
        }

        if (!item)
        {
            char undefined_name[1024];
            csnzprintf(undefined_name, sizeof(undefined_name), "UNDEFINED: %s", variable);
            item = DEBUG_MENU_NEW(c_debug_menu_item)(menu, undefined_name, NULL, false, false);
        }

        assert_tag_debug_untracked_jul_11_2011(902, item != NULL);
        menu->add_item(item);
    }
    else
    {
        csnzprintf(error_buffer, error_buffer_size, "global variable debug menu items must define a variable");
        error = error_buffer;
    }
    return error;
}

long find_hs_global_by_name(char const * hs_global_name, bool * determinize)
{
    long external_global_index;
    {
        char const * global_prefixes[] = { "determinize ", "undeterminize ", "" };
        external_global_index = NONE;
        assert_decomp(hs_global_name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_value_hs_global_external.h", 88);

        if (determinize)
        {
            *determinize = false;
        }

        for (long prefix_index = 0; prefix_index < NUMBEROF(global_prefixes); prefix_index++)
        {
            long prefix_length = strlen(global_prefixes[prefix_index]);
            if (csstrnicmp(hs_global_name, global_prefixes[prefix_index], prefix_length) == 0)
            {
                char const * name = hs_global_name + prefix_length;
                for (long global_index = 0; global_index < k_hs_external_global_count; global_index++)
                {
                    hs_global_external const * global = hs_external_globals[global_index];
                    if (csstricmp(name, global->name) == 0 && hs_external_globals[global_index]->pointer)
                    {
                        switch (hs_external_globals[global_index]->type)
                        {
                        case _hs_type_boolean:
                        case _hs_type_real:
                        case _hs_type_short_integer:
                        case _hs_type_long_integer:
                            external_global_index = global_index;
                            if (determinize && prefix_index == 0)
                            {
                                *determinize = true;
                            }
                            break;
                        }
                    }
                }
            }
            if (external_global_index != NONE)
            {
                break;
            }
        }
    }
    return external_global_index;
}

char const * debug_menu_build_item_command(c_debug_menu * menu, char * error_buffer, long error_buffer_size)
{
    char const * error = NULL;
    if (g_parser_state.m_has_variable)
    {
        char const * command = g_parser_state.m_variable;
        char const * name = g_parser_state.m_has_name ? g_parser_state.m_name : command;
        c_debug_menu_item * item = DEBUG_MENU_NEW(c_debug_menu_item_hs_command)(menu, name, command);
        menu->add_item(item);
    }
    else
    {
        csnzprintf(error_buffer, error_buffer_size, "command menu items must define a variable");
        error = error_buffer;
    }
    return error;
}

c_debug_menu * debug_menu_build_menu(e_property_owners owner, c_debug_menu * parent, char * error_buffer, long error_buffer_size)
{
    char const * name = g_parser_state.m_has_name ? g_parser_state.m_name : "untitled menu";
    char const * caption = g_parser_state.m_has_caption ? g_parser_state.m_caption : "";
    c_debug_menu * new_menu;

    for (long index = 0; index < NUMBEROF(g_parser_state.m_name); index++)
    {
        if (g_parser_state.m_name[index] == '.')
        {
            g_parser_state.m_name[index] = ',';
        }
    }
    switch (owner)
    {
    case _property_owner_menu:
        new_menu = new c_debug_menu_scroll(parent, 24, name);
        break;
    case _property_owner_zone_set_menu:
        new_menu = new c_debug_menu_zone_sets(parent, 24, name);
        break;
    case _property_owner_create_zone_set_menu:
        new_menu = new c_debug_menu_create_zone_set(parent, 24, name);
        break;
    case _property_owner_error_geometry_settings_menu:
        new_menu = new c_debug_menu_error_geometry_settings(parent, 24, name);
        break;
    case _property_owner_saved_film_marker_goto_menu:
        new_menu = new c_debug_menu_saved_film_marker_goto(parent, 24, name);
        break;
    case _property_owner_scenario_loader:
        new_menu = new c_debug_menu_scenario_loader(parent, 24, name);
        break;
    case _property_owner_object_dropper:
        new_menu = new c_debug_menu_object_dropper(parent, 24, name);
        break;
    default:
        DEBUG_MENU_UNREACHABLE(1022);
        break;
    }

    c_debug_menu_item * item = DEBUG_MENU_NEW(c_debug_menu_item_numbered)(parent, name, new_menu, false);
    new_menu->set_caption(caption);
    parent->add_item(item);
    return new_menu;
}

bool string_in_string_case_insensitive(char const * source, char const * find)
{
    assert_tag_debug_untracked_jul_11_2011(1038, source && find);

    char source_char = static_cast<char>(IN_RANGE_INCLUSIVE(*source, 'A', 'Z') ? *source - 'A' + 'a' : *source);
    char find_char = static_cast<char>(IN_RANGE_INCLUSIVE(*find, 'A', 'Z') ? *find - 'A' + 'a' : *find);
    while (source_char == find_char || !find_char)
    {
        if (!find_char)
        {
            return true;
        }
        if (!source_char)
        {
            return false;
        }

        source++;
        find++;
        source_char = static_cast<char>(IN_RANGE_INCLUSIVE(*source, 'A', 'Z') ? *source - 'A' + 'a' : *source);
        find_char = static_cast<char>(IN_RANGE_INCLUSIVE(*find, 'A', 'Z') ? *find - 'A' + 'a' : *find);
    }
    return false;
}
