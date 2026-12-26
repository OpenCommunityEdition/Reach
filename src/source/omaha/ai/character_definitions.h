#ifndef __CHARACTER_DEFINITIONS_H__
#define __CHARACTER_DEFINITIONS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum
{
    CHARACTER_DEFINITION_TAG = 'char',
    k_character_engage_properties_offset = 0x120,
};

/* ---------- definitions */

struct character_definition
{
    unsigned char pad_00[0x40];
    long style_index;
};

struct s_character_definition_iterator
{
    unsigned char pad_00[0x20];
    long character_definition_index;
};

class c_character_weapon_properties_internal
{
public:
    unsigned char m_reserved_00[0x14];
    float maximum_firing_range;
    unsigned char m_reserved_18[0xC4 - 0x18];
};

class c_character_engage_properties_internal
{
public:
    unsigned char m_reserved_00[0x50];
    float default_combat_range_min;
    float default_combat_range_max;
    unsigned char m_reserved_58[0x04];
    float default_firing_range_max;
};

template<typename t_properties>
class c_character_runtime_properties
{
public:
    c_character_runtime_properties(void);
    bool valid(void) const;
    t_properties const * get_properties(void);

    t_properties m_properties;
    bool m_valid;
};

/* ---------- prototypes */

extern void character_definition_iterator_new(s_character_definition_iterator * iterator, long actor_index);
extern long character_definition_iterator_next(s_character_definition_iterator * iterator);

extern void actor_weapon_properties_get(long actor_index, c_character_runtime_properties<c_character_weapon_properties_internal> & properties);
extern void actor_weapon_properties_get(long actor_index, long weapon_definition_index, c_character_runtime_properties<c_character_weapon_properties_internal> & properties);
extern bool actor_get_weapon_bounds(long actor_index, c_character_weapon_properties_internal const * weapon_properties, float * range_min, float * range_max, float * firing_range_max);

template<typename t_properties, int k_offset>
extern void actor_get_character_definition_properties(long actor_index, c_character_runtime_properties<t_properties> & properties);

/* ---------- globals */

/* ---------- public code */

#endif // __CHARACTER_DEFINITIONS_H__
