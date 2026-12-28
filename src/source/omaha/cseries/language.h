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
    k_language_count = 12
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
extern e_region get_current_region(void);

extern char const * get_current_language_suffix(bool english_is_empty);
extern char const * get_language_suffix(e_language language, bool use_fallback);
extern char const * get_language_iso_639_1_name(e_language language);

/* ---------- globals */

/* ---------- public code */

#endif // __LANGUAGE_H__
