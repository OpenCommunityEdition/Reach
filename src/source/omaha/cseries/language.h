#pragma once
#ifndef __LANGUAGE_H__
#define __LANGUAGE_H__

/* ---------- headers */

/* ---------- constants */

enum e_language;

enum e_language;

enum e_language
{
    _language_invalid = -1,
    _language_english = 0,
    _language_japanese,
    _language_german,
    _language_french,
    _language_spanish,
    _language_mexican,
    _language_italian,
    _language_korean,
    _language_chinese_traditional,
    _language_chinese_simplified,
    _language_portuguese,
    _language_polish,
    k_language_count = 12
};

enum e_locale
{
    _locale_invalid = -1,
    _locale_australia = 0,
    _locale_austria,
    _locale_belgium,
    _locale_brazil,
    _locale_canada,
    _locale_chile,
    _locale_china,
    _locale_colombia,
    _locale_czech_republic,
    _locale_denmark,
    _locale_finland,
    _locale_france,
    _locale_germany,
    _locale_greece,
    _locale_hong_kong,
    _locale_hungary,
    _locale_india,
    _locale_ireland,
    _locale_italy,
    _locale_japan,
    _locale_korea,
    _locale_mexico,
    _locale_netherlands,
    _locale_new_zealand,
    _locale_norway,
    _locale_poland,
    _locale_portugal,
    _locale_singapore,
    _locale_slovak_republic,
    _locale_south_africa,
    _locale_spain,
    _locale_sweden,
    _locale_switzerland,
    _locale_taiwan,
    _locale_great_britain,
    _locale_united_states,
    k_locale_count
};

enum e_region
{
    _region_invalid = -1,
    _region_north_america = 0,
    _region_asia_all,
    _region_asia_japan,
    _region_asia_china,
    _region_asia_remainder,
    _region_europe_all,
    _region_europe_australia_new_zealand,
    _region_europe_remainder,
    _region_planet_earth_remainder,
    _region_devkit,
    _region_manufacturing,
    k_region_count
};

/* ---------- definitions */

/* ---------- prototypes */

extern e_language get_current_language(void);
extern e_language get_language_from_display_name_slow(char const * display_name);
extern void set_current_language(e_language language);
extern void set_current_language_from_display_name_slow(char const * display_name);
extern bool does_current_language_have_supported_fonts(void);
extern e_region get_current_region(void);
extern e_locale get_current_locale(void);

extern char const * get_current_language_suffix(bool english_is_empty);
extern char const * get_language_suffix(e_language language, bool use_fallback);
extern char const * get_language_display_name(e_language language);
extern char const * get_language_iso_639_1_name(e_language language);
extern void get_localized_data_directory_name(e_language language, char * buffer, long count);

extern long get_xbox_locale_from_e_locale(e_locale locale);
extern e_locale get_e_locale_from_xbox_locale(long xbox_locale);
extern e_region get_e_region_from_xbox_region(long xbox_region);
extern e_language get_e_language_from_xbox_language(unsigned long xbox_language);

extern e_language & operator++(e_language & language);

/* ---------- globals */

/* ---------- public code */

#endif // __LANGUAGE_H__
