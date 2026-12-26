#pragma once
#ifndef __DAMAGE_REPORTING_H__
#define __DAMAGE_REPORTING_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_damage_reporting_type
{
    _damage_reporting_type_none = -1,
    _damage_reporting_type_unknown = 0,
    _damage_reporting_type_script = 2,
    _damage_reporting_type_falling = 42,
    k_damage_reporting_type_count = 82
};

enum e_damage_reporting_modifier
{
    _damage_reporting_modifier_none = 0,
    k_damage_reporting_modifier_count = 6
};

/* ---------- definitions */

struct s_damage_reporting_info
{
    s_damage_reporting_info(void);

    c_enum_no_init<e_damage_reporting_type, unsigned char, 0, k_damage_reporting_type_count, s_default_enum_string_resolver> type;
    c_enum<e_damage_reporting_modifier, unsigned char, 0, k_damage_reporting_modifier_count, s_default_enum_string_resolver> modifier;
};

/* ---------- prototypes */

extern e_damage_reporting_type damage_reporting_info_get_type(s_damage_reporting_info const & damage_reporting_info);
extern void damage_reporting_info_build(s_damage_reporting_info * info, e_damage_reporting_type type, e_damage_reporting_modifier modifier);

/* ---------- globals */

/* ---------- public code */

#endif // __DAMAGE_REPORTING_H__
