/* ---------- headers */

#include <xtl.h>

#include "omaha\cseries\language.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\interface\user_interface_window_manager.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_manager.h"
#include "omaha\text\font_loading.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\language.cpp"

/* ---------- constants */

enum
{
    k_xbox_region_north_america = 0x00FF,
    k_xbox_region_asia_japan = 0x0101,
    k_xbox_region_asia_china = 0x0102,
    k_xbox_region_asia_remainder = 0x01FC,
    k_xbox_region_asia_all = 0x01FF,
    k_xbox_region_europe_australia_new_zealand = 0x0201,
    k_xbox_region_europe_remainder = 0x02FE,
    k_xbox_region_europe_all = 0x02FF,
    k_xbox_region_planet_earth_remainder = 0x03FF,
    k_xbox_region_devkit = 0x7FFF,
    k_xbox_region_manufacturing = 0x8000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static e_language g_current_language = _language_invalid;
static e_locale g_current_locale = _locale_invalid;
static e_region g_current_region = _region_invalid;

/* ---------- public code */

e_language get_current_language(void)
{
    if (g_current_language == _language_invalid)
    {
        g_current_language = get_e_language_from_xbox_language(XGetLanguage());
    }
    return g_current_language;
}

e_language get_language_from_display_name_slow(char const * display_name)
{
    e_language result = _language_invalid;

    for (e_language language = _language_english; language < k_language_count; ++language)
    {
        if (csstricmp(display_name, get_language_display_name(language)) == 0)
        {
            result = language;
            break;
        }
    }

    return result;
}

void set_current_language(e_language language)
{
    assert_tag_debug_untracked_jul_11_2011(64, language!=_language_invalid);

    if (language != g_current_language)
    {
        sound_manager_prepare_for_language_change();
        g_current_language = language;
        font_reload();
        window_manager_reset_screens();
        sound_manager_handle_language_change();
    }
}

void set_current_language_from_display_name_slow(char const * display_name)
{
    e_language language = get_language_from_display_name_slow(display_name);
    if (language != _language_invalid)
    {
        set_current_language(language);
    }
    else
    {
        generate_event(_event_error, "invalid language '%s'", display_name);
    }
}

bool does_current_language_have_supported_fonts(void)
{
    bool supported_fonts = false;
    unsigned long language_id = XTLGetLanguage();
    if (language_id > 0)
    {
        if (language_id > XC_LANGUAGE_SCHINESE)
        {
        }
        else
        {
            supported_fonts = true;
        }
    }
    return supported_fonts;
}

char const * get_language_suffix(e_language language, bool english_is_empty)
{
    char const * suffix = NULL;

    switch (language)
    {
    case _language_english:
        suffix = english_is_empty ? "" : "en";
        break;
    case _language_japanese:
        suffix = "jpn";
        break;
    case _language_german:
        suffix = "de";
        break;
    case _language_french:
        suffix = "fr";
        break;
    case _language_spanish:
        suffix = "sp";
        break;
    case _language_mexican:
        suffix = "mx";
        break;
    case _language_italian:
        suffix = "it";
        break;
    case _language_korean:
        suffix = "kor";
        break;
    case _language_chinese_traditional:
        suffix = "cht";
        break;
    case _language_chinese_simplified:
        suffix = "chs";
        break;
    case _language_portuguese:
        suffix = "pt";
        break;
    case _language_polish:
        suffix = "pl";
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(150, "unreachable");
        break;
    }

    return suffix;
}

char const * get_current_language_suffix(bool english_is_empty)
{
    e_language current_language = get_current_language();
    char const * suffix = get_language_suffix(current_language, english_is_empty);
    return suffix;
}

char const * get_language_display_name(e_language language)
{
    char const * display_name = "";

    switch (language)
    {
    case _language_english:
        display_name = "english";
        break;
    case _language_japanese:
        display_name = "japanese";
        break;
    case _language_german:
        display_name = "german";
        break;
    case _language_french:
        display_name = "french";
        break;
    case _language_spanish:
        display_name = "spanish";
        break;
    case _language_mexican:
        display_name = "mexican";
        break;
    case _language_italian:
        display_name = "italian";
        break;
    case _language_korean:
        display_name = "korean";
        break;
    case _language_chinese_traditional:
        display_name = "chinese-traditional";
        break;
    case _language_chinese_simplified:
        display_name = "chinese-simplified";
        break;
    case _language_portuguese:
        display_name = "portuguese";
        break;
    case _language_polish:
        display_name = "polish";
        break;
    }

    return display_name;
}

char const * get_language_iso_639_1_name(e_language language)
{
    char const * name = "";

    switch (language)
    {
    case _language_english:
        name = "en-US";
        break;
    case _language_japanese:
        name = "jp-JP";
        break;
    case _language_german:
        name = "de-DE";
        break;
    case _language_french:
        name = "fr-FR";
        break;
    case _language_spanish:
        name = "es-ES";
        break;
    case _language_mexican:
        name = "es-MX";
        break;
    case _language_italian:
        name = "it-IT";
        break;
    case _language_korean:
        name = "ko-KR";
        break;
    case _language_chinese_traditional:
        name = "zh-TW";
        break;
    case _language_chinese_simplified:
        name = "zh-CN";
        break;
    case _language_portuguese:
        name = "pt-PT";
        break;
    case _language_polish:
        name = "pl-PL";
        break;
    }

    return name;
}

void get_localized_data_directory_name(e_language language, char * buffer, long count)
{
    assert_tag_debug_untracked_jul_11_2011(218, buffer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(219, count>0);

    char const * suffix = get_language_suffix(language, true);
    buffer[0] = '\0';
    csstrnzcat(buffer, "data", count);
    if (suffix[0] != '\0')
    {
        csstrnzcat(buffer, "_", count);
        csstrnzcat(buffer, suffix, count);
    }
}

e_locale get_current_locale(void)
{
    if (g_current_locale == _locale_invalid)
    {
        g_current_locale = get_e_locale_from_xbox_locale(XGetLocale());
    }
    return g_current_locale;
}

long get_xbox_locale_from_e_locale(e_locale locale)
{
    long xbox_locale = 0;

    switch (locale)
    {
    case _locale_australia: xbox_locale = XC_LOCALE_AUSTRALIA; break;
    case _locale_austria: xbox_locale = XC_LOCALE_AUSTRIA; break;
    case _locale_belgium: xbox_locale = XC_LOCALE_BELGIUM; break;
    case _locale_brazil: xbox_locale = XC_LOCALE_BRAZIL; break;
    case _locale_canada: xbox_locale = XC_LOCALE_CANADA; break;
    case _locale_chile: xbox_locale = XC_LOCALE_CHILE; break;
    case _locale_china: xbox_locale = XC_LOCALE_CHINA; break;
    case _locale_colombia: xbox_locale = XC_LOCALE_COLOMBIA; break;
    case _locale_czech_republic: xbox_locale = XC_LOCALE_CZECH_REPUBLIC; break;
    case _locale_denmark: xbox_locale = XC_LOCALE_DENMARK; break;
    case _locale_finland: xbox_locale = XC_LOCALE_FINLAND; break;
    case _locale_france: xbox_locale = XC_LOCALE_FRANCE; break;
    case _locale_germany: xbox_locale = XC_LOCALE_GERMANY; break;
    case _locale_greece: xbox_locale = XC_LOCALE_GREECE; break;
    case _locale_hong_kong: xbox_locale = XC_LOCALE_HONG_KONG; break;
    case _locale_hungary: xbox_locale = XC_LOCALE_HUNGARY; break;
    case _locale_india: xbox_locale = XC_LOCALE_INDIA; break;
    case _locale_ireland: xbox_locale = XC_LOCALE_IRELAND; break;
    case _locale_italy: xbox_locale = XC_LOCALE_ITALY; break;
    case _locale_japan: xbox_locale = XC_LOCALE_JAPAN; break;
    case _locale_korea: xbox_locale = XC_LOCALE_KOREA; break;
    case _locale_mexico: xbox_locale = XC_LOCALE_MEXICO; break;
    case _locale_netherlands: xbox_locale = XC_LOCALE_NETHERLANDS; break;
    case _locale_new_zealand: xbox_locale = XC_LOCALE_NEW_ZEALAND; break;
    case _locale_norway: xbox_locale = XC_LOCALE_NORWAY; break;
    case _locale_poland: xbox_locale = XC_LOCALE_POLAND; break;
    case _locale_portugal: xbox_locale = XC_LOCALE_PORTUGAL; break;
    case _locale_singapore: xbox_locale = XC_LOCALE_SINGAPORE; break;
    case _locale_slovak_republic: xbox_locale = XC_LOCALE_SLOVAK_REPUBLIC; break;
    case _locale_south_africa: xbox_locale = XC_LOCALE_SOUTH_AFRICA; break;
    case _locale_spain: xbox_locale = XC_LOCALE_SPAIN; break;
    case _locale_sweden: xbox_locale = XC_LOCALE_SWEDEN; break;
    case _locale_switzerland: xbox_locale = XC_LOCALE_SWITZERLAND; break;
    case _locale_taiwan: xbox_locale = XC_LOCALE_TAIWAN; break;
    case _locale_great_britain: xbox_locale = XC_LOCALE_GREAT_BRITAIN; break;
    case _locale_united_states: xbox_locale = XC_LOCALE_UNITED_STATES; break;
    }

    return xbox_locale;
}

e_locale get_e_locale_from_xbox_locale(long xbox_locale)
{
    e_locale locale = _locale_united_states;

    switch (xbox_locale)
    {
    case XC_LOCALE_AUSTRALIA: locale = _locale_australia; break;
    case XC_LOCALE_AUSTRIA: locale = _locale_austria; break;
    case XC_LOCALE_BELGIUM: locale = _locale_belgium; break;
    case XC_LOCALE_BRAZIL: locale = _locale_brazil; break;
    case XC_LOCALE_CANADA: locale = _locale_canada; break;
    case XC_LOCALE_CHILE: locale = _locale_chile; break;
    case XC_LOCALE_CHINA: locale = _locale_china; break;
    case XC_LOCALE_COLOMBIA: locale = _locale_colombia; break;
    case XC_LOCALE_CZECH_REPUBLIC: locale = _locale_czech_republic; break;
    case XC_LOCALE_DENMARK: locale = _locale_denmark; break;
    case XC_LOCALE_FINLAND: locale = _locale_finland; break;
    case XC_LOCALE_FRANCE: locale = _locale_france; break;
    case XC_LOCALE_GERMANY: locale = _locale_germany; break;
    case XC_LOCALE_GREECE: locale = _locale_greece; break;
    case XC_LOCALE_HONG_KONG: locale = _locale_hong_kong; break;
    case XC_LOCALE_HUNGARY: locale = _locale_hungary; break;
    case XC_LOCALE_INDIA: locale = _locale_india; break;
    case XC_LOCALE_IRELAND: locale = _locale_ireland; break;
    case XC_LOCALE_ITALY: locale = _locale_italy; break;
    case XC_LOCALE_JAPAN: locale = _locale_japan; break;
    case XC_LOCALE_KOREA: locale = _locale_korea; break;
    case XC_LOCALE_MEXICO: locale = _locale_mexico; break;
    case XC_LOCALE_NETHERLANDS: locale = _locale_netherlands; break;
    case XC_LOCALE_NEW_ZEALAND: locale = _locale_new_zealand; break;
    case XC_LOCALE_NORWAY: locale = _locale_norway; break;
    case XC_LOCALE_POLAND: locale = _locale_poland; break;
    case XC_LOCALE_PORTUGAL: locale = _locale_portugal; break;
    case XC_LOCALE_SINGAPORE: locale = _locale_singapore; break;
    case XC_LOCALE_SLOVAK_REPUBLIC: locale = _locale_slovak_republic; break;
    case XC_LOCALE_SOUTH_AFRICA: locale = _locale_south_africa; break;
    case XC_LOCALE_SPAIN: locale = _locale_spain; break;
    case XC_LOCALE_SWEDEN: locale = _locale_sweden; break;
    case XC_LOCALE_SWITZERLAND: locale = _locale_switzerland; break;
    case XC_LOCALE_TAIWAN: locale = _locale_taiwan; break;
    case XC_LOCALE_GREAT_BRITAIN: locale = _locale_great_britain; break;
    case XC_LOCALE_UNITED_STATES: locale = _locale_united_states; break;
    }

    return locale;
}

e_region get_current_region(void)
{
    if (g_current_region == _region_invalid)
    {
        g_current_region = get_e_region_from_xbox_region(XGetGameRegion());
    }
    return g_current_region;
}

e_region get_e_region_from_xbox_region(long xbox_region)
{
    e_region region = _region_north_america;

    switch (xbox_region)
    {
    case k_xbox_region_north_america: region = _region_north_america; break;
    case k_xbox_region_asia_all: region = _region_asia_all; break;
    case k_xbox_region_asia_japan: region = _region_asia_japan; break;
    case k_xbox_region_asia_china: region = _region_asia_china; break;
    case k_xbox_region_asia_remainder: region = _region_asia_remainder; break;
    case k_xbox_region_europe_all: region = _region_europe_all; break;
    case k_xbox_region_europe_australia_new_zealand: region = _region_europe_australia_new_zealand; break;
    case k_xbox_region_europe_remainder: region = _region_europe_remainder; break;
    case k_xbox_region_planet_earth_remainder: region = _region_planet_earth_remainder; break;
    case k_xbox_region_devkit: region = _region_devkit; break;
    case k_xbox_region_manufacturing: region = _region_manufacturing; break;
    }

    return region;
}

e_language get_e_language_from_xbox_language(unsigned long xbox_language)
{
    e_language language = _language_invalid;

    if (language == _language_invalid)
    {
        switch (xbox_language)
        {
        case XC_LANGUAGE_ENGLISH:
            language = _language_english;
            break;
        case XC_LANGUAGE_JAPANESE:
            language = _language_japanese;
            break;
        case XC_LANGUAGE_GERMAN:
            language = _language_german;
            break;
        case XC_LANGUAGE_FRENCH:
            language = _language_french;
            break;
        case XC_LANGUAGE_SPANISH:
            switch (get_current_locale())
            {
            case _locale_canada:
            case _locale_chile:
            case _locale_colombia:
            case _locale_mexico:
            case _locale_united_states:
                language = _language_mexican;
                break;
            default:
                language = _language_spanish;
                break;
            }
            break;
        case XC_LANGUAGE_ITALIAN:
            language = _language_italian;
            break;
        case XC_LANGUAGE_KOREAN:
            language = _language_korean;
            break;
        case XC_LANGUAGE_TCHINESE:
            language = _language_chinese_traditional;
            break;
        case XC_LANGUAGE_SCHINESE:
            language = _language_chinese_simplified;
            break;
        case XC_LANGUAGE_PORTUGUESE:
            language = _language_portuguese;
            break;
        default:
            language = _language_english;
            break;
        }
    }

    return language;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
