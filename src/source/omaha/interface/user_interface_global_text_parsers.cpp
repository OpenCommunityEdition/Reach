/* ---------- headers */

#include "omaha\interface\user_interface_global_text_parsers.h"

#include <string.h>
#include <time.h>

#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\user_interface_html_text_parsers.h"
#include "omaha\interface\user_interface_text_parser.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_global_text_parsers.cpp"

/* ---------- constants */

enum
{
    k_string_id_invalid = -1,
    k_string_id_monday = 0x161,
    k_string_id_tuesday = 0x162,
    k_string_id_wednesday = 0x163,
    k_string_id_thursday = 0x164,
    k_string_id_friday = 0x165,
    k_string_id_saturday = 0x166,
    k_string_id_sunday = 0x167,
    k_string_id_january = 0x168,
    k_string_id_february = 0x169,
    k_string_id_march = 0x16A,
    k_string_id_april = 0x16B,
    k_string_id_may = 0x16C,
    k_string_id_june = 0x16D,
    k_string_id_july = 0x16E,
    k_string_id_august = 0x16F,
    k_string_id_september = 0x170,
    k_string_id_october = 0x171,
    k_string_id_november = 0x172,
    k_string_id_december = 0x173,
};

/* ---------- definitions */

/* ---------- prototypes */

static bool parse_build_number(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_version_number(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_controller0_gamertag(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_controller_gamertag(e_controller_index controller_index, wchar_t * buffer, long buffer_length);
static bool parse_controller1_gamertag(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_controller2_gamertag(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_controller3_gamertag(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_day_of_week(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool get_current_time_tm(tm * date_time);
static bool parse_day(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_month_name(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_month(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_year(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_time_hours_mins_secs(void * this_ptr, wchar_t * buffer, long buffer_length);
static bool parse_time_hours_mins(void * this_ptr, wchar_t * buffer, long buffer_length);

/* ---------- globals */

/* ---------- private variables */

static c_html_comment_game_tag_parser g_html_comment_tag_parser;
static c_html_line_break_game_tag_parser g_html_line_break_tag_parser;
static c_html_paragraph_game_tag_parser g_html_paragraph_tag_parser;
static c_html_paragraph_close_game_tag_parser g_html_paragraph_close_tag_parser;
static c_html_div_game_tag_parser g_html_div_tag_parser;
static c_html_div_close_game_tag_parser g_html_div_close_tag_parser;
static c_html_font_game_tag_parser g_html_font_tag_parser;
static c_html_font_close_game_tag_parser g_html_font_close_tag_parser;
static c_color_game_tag_parser g_color_tag_parser;
static c_color_close_game_tag_parser g_color_close_tag_parser;
static c_magic_string_game_tag_parser g_build_number_parser(L"<build_number", NULL, parse_build_number);
static c_magic_string_game_tag_parser g_version_number_parser(L"<version_number", NULL, parse_version_number);
static c_magic_string_game_tag_parser g_player0_gamertag_parser(L"<controller0_gamertag", NULL, parse_controller0_gamertag);
static c_magic_string_game_tag_parser g_player1_gamertag_parser(L"<controller1_gamertag", NULL, parse_controller1_gamertag);
static c_magic_string_game_tag_parser g_player2_gamertag_parser(L"<controller2_gamertag", NULL, parse_controller2_gamertag);
static c_magic_string_game_tag_parser g_player3_gamertag_parser(L"<controller3_gamertag", NULL, parse_controller3_gamertag);
static c_magic_string_game_tag_parser g_day_of_week_parser(L"<day_of_week", NULL, parse_day_of_week);
static c_magic_string_game_tag_parser g_day_parser(L"<day", NULL, parse_day);
static c_magic_string_game_tag_parser g_month_name_parser(L"<month_name", NULL, parse_month_name);
static c_magic_string_game_tag_parser g_month_parser(L"<month", NULL, parse_month);
static c_magic_string_game_tag_parser g_year_parser(L"<year", NULL, parse_year);
static c_magic_string_game_tag_parser g_time_hours_mins_seconds_parser(L"<time_hms", NULL, parse_time_hours_mins_secs);
static c_magic_string_game_tag_parser g_time_hours_mins_parser(L"<time_hm", NULL, parse_time_hours_mins);

/* ---------- public code */

void user_interface_register_global_text_parsers(void)
{
    user_interface_text_parser_register(&g_html_comment_tag_parser, -1);
    user_interface_text_parser_register(&g_html_line_break_tag_parser, -1);
    user_interface_text_parser_register(&g_html_paragraph_tag_parser, -1);
    user_interface_text_parser_register(&g_html_paragraph_close_tag_parser, -1);
    user_interface_text_parser_register(&g_html_div_tag_parser, -1);
    user_interface_text_parser_register(&g_html_div_close_tag_parser, -1);
    user_interface_text_parser_register(&g_html_font_tag_parser, -1);
    user_interface_text_parser_register(&g_html_font_close_tag_parser, -1);
    user_interface_text_parser_register(&g_color_tag_parser, -1);
    user_interface_text_parser_register(&g_color_close_tag_parser, -1);
    user_interface_text_parser_register(&g_build_number_parser, -1);
    user_interface_text_parser_register(&g_version_number_parser, -1);
    user_interface_text_parser_register(&g_player0_gamertag_parser, -1);
    user_interface_text_parser_register(&g_player1_gamertag_parser, -1);
    user_interface_text_parser_register(&g_player2_gamertag_parser, -1);
    user_interface_text_parser_register(&g_player3_gamertag_parser, -1);
    user_interface_text_parser_register(&g_day_of_week_parser, -1);
    user_interface_text_parser_register(&g_day_parser, -1);
    user_interface_text_parser_register(&g_month_name_parser, -1);
    user_interface_text_parser_register(&g_month_parser, -1);
    user_interface_text_parser_register(&g_year_parser, -1);
    user_interface_text_parser_register(&g_time_hours_mins_seconds_parser, -1);
    user_interface_text_parser_register(&g_time_hours_mins_parser, -1);
}

void user_interface_unregister_global_text_parsers(void)
{
    user_interface_text_parser_unregister(&g_html_comment_tag_parser, -1);
    user_interface_text_parser_unregister(&g_html_line_break_tag_parser, -1);
    user_interface_text_parser_unregister(&g_html_paragraph_tag_parser, -1);
    user_interface_text_parser_unregister(&g_html_paragraph_close_tag_parser, -1);
    user_interface_text_parser_unregister(&g_html_div_tag_parser, -1);
    user_interface_text_parser_unregister(&g_html_div_close_tag_parser, -1);
    user_interface_text_parser_unregister(&g_html_font_tag_parser, -1);
    user_interface_text_parser_unregister(&g_html_font_close_tag_parser, -1);
    user_interface_text_parser_unregister(&g_color_tag_parser, -1);
    user_interface_text_parser_unregister(&g_color_close_tag_parser, -1);
    user_interface_text_parser_unregister(&g_build_number_parser, -1);
    user_interface_text_parser_unregister(&g_version_number_parser, -1);
    user_interface_text_parser_unregister(&g_player0_gamertag_parser, -1);
    user_interface_text_parser_unregister(&g_player1_gamertag_parser, -1);
    user_interface_text_parser_unregister(&g_player2_gamertag_parser, -1);
    user_interface_text_parser_unregister(&g_player3_gamertag_parser, -1);
    user_interface_text_parser_unregister(&g_day_of_week_parser, -1);
    user_interface_text_parser_unregister(&g_day_parser, -1);
    user_interface_text_parser_unregister(&g_month_name_parser, -1);
    user_interface_text_parser_unregister(&g_month_parser, -1);
    user_interface_text_parser_unregister(&g_year_parser, -1);
    user_interface_text_parser_unregister(&g_time_hours_mins_seconds_parser, -1);
    user_interface_text_parser_unregister(&g_time_hours_mins_parser, -1);
}

/* ---------- private code */

static bool parse_build_number(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    assert_tag_debug_untracked_jul_11_2011(157, buffer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(158, buffer_length>0);

    char const * build_name = version_get_build_name();
    char const * build_string = version_get_build_string();

    if (strlen(build_name) <= 1)
    {
        usnzprintf(buffer, buffer_length, L"build number: %hs", build_string);
    }
    else
    {
        usnzprintf(buffer, buffer_length, L"build number: %hs (%hs)", build_string, build_name);
    }

    return true;
}

static bool parse_version_number(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    assert_tag_debug_untracked_jul_11_2011(184, buffer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(185, buffer_length>0);

    usnzprintf(buffer, buffer_length, L"");

    return true;
}

static bool parse_controller0_gamertag(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    return parse_controller_gamertag(static_cast<e_controller_index>(0), buffer, buffer_length);
}

static bool parse_controller_gamertag(e_controller_index controller_index, wchar_t * buffer, long buffer_length)
{
    bool success = false;
    if (VALID_INDEX(controller_index, k_number_of_controllers))
    {
        c_controller_interface const * controller = controller_get(controller_index);
        if (controller->in_use())
        {
            ustrnzcpy(buffer, controller->get_display_name(), buffer_length);
            success = true;
        }
    }
    return success;
}

static bool parse_controller1_gamertag(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    return parse_controller_gamertag(static_cast<e_controller_index>(1), buffer, buffer_length);
}

static bool parse_controller2_gamertag(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    return parse_controller_gamertag(static_cast<e_controller_index>(2), buffer, buffer_length);
}

static bool parse_controller3_gamertag(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    return parse_controller_gamertag(static_cast<e_controller_index>(3), buffer, buffer_length);
}

static bool parse_day_of_week(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    bool success = false;

    tm date_time;
    if (get_current_time_tm(&date_time))
    {
        long value = k_string_id_invalid;

        switch (date_time.tm_wday)
        {
        case 0:
            value = k_string_id_sunday;
            break;
        case 1:
            value = k_string_id_monday;
            break;
        case 2:
            value = k_string_id_tuesday;
            break;
        case 3:
            value = k_string_id_wednesday;
            break;
        case 4:
            value = k_string_id_thursday;
            break;
        case 5:
            value = k_string_id_friday;
            break;
        case 6:
            value = k_string_id_saturday;
            break;
        default:
            value = k_string_id_invalid;
            break;
        }

        if (value != k_string_id_invalid)
        {
            c_static_wchar_string<1024> text_buffer;
            if (user_interface_global_string_get(value, &text_buffer))
            {
                text_buffer.copy_to(buffer, static_cast<unsigned int>(buffer_length));
                success = true;
            }
        }
    }

    return success;
}

static bool get_current_time_tm(tm * date_time)
{
    __time64_t now = time(NULL);
    bool success = localtime_s(date_time, &now) == 0;
    return success;
}

static bool parse_day(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    bool success = false;

    tm date_time;
    if (get_current_time_tm(&date_time))
    {
        usnzprintf(buffer, buffer_length, L"%02d", date_time.tm_mday);
        success = *buffer != 0;
    }

    return success;
}

static bool parse_month_name(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    bool success = false;

    tm date_time;
    if (get_current_time_tm(&date_time))
    {
        long value = k_string_id_invalid;

        switch (date_time.tm_mon)
        {
        case 0:
            value = k_string_id_january;
            break;
        case 1:
            value = k_string_id_february;
            break;
        case 2:
            value = k_string_id_march;
            break;
        case 3:
            value = k_string_id_april;
            break;
        case 4:
            value = k_string_id_may;
            break;
        case 5:
            value = k_string_id_june;
            break;
        case 6:
            value = k_string_id_july;
            break;
        case 7:
            value = k_string_id_august;
            break;
        case 8:
            value = k_string_id_september;
            break;
        case 9:
            value = k_string_id_october;
            break;
        case 10:
            value = k_string_id_november;
            break;
        case 11:
            value = k_string_id_december;
            break;
        default:
            value = k_string_id_invalid;
            break;
        }

        if (value != k_string_id_invalid)
        {
            c_static_wchar_string<1024> text_buffer;
            if (user_interface_global_string_get(value, &text_buffer))
            {
                text_buffer.copy_to(buffer, static_cast<unsigned int>(buffer_length));
                success = true;
            }
        }
    }

    return success;
}

static bool parse_month(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    bool success = false;

    tm date_time;
    if (get_current_time_tm(&date_time))
    {
        usnzprintf(buffer, buffer_length, L"%02d", date_time.tm_mon);
        success = *buffer != 0;
    }

    return success;
}

static bool parse_year(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    bool success = false;

    tm date_time;
    if (get_current_time_tm(&date_time))
    {
        usnzprintf(buffer, buffer_length, L"%d", date_time.tm_year + 1900);
        success = *buffer != 0;
    }

    return success;
}

static bool parse_time_hours_mins_secs(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    bool success = false;

    tm date_time;
    if (get_current_time_tm(&date_time))
    {
        usnzprintf(buffer, buffer_length, L"%02d:%02d:%02d", date_time.tm_hour, date_time.tm_min, date_time.tm_sec);
        success = *buffer != 0;
    }

    return success;
}

static bool parse_time_hours_mins(void * this_ptr, wchar_t * buffer, long buffer_length)
{
    bool success = false;

    tm date_time;
    if (get_current_time_tm(&date_time))
    {
        usnzprintf(buffer, buffer_length, L"%02d:%02d", date_time.tm_hour, date_time.tm_min);
        success = *buffer != 0;
    }

    return success;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
