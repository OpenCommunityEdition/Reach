#pragma once
#ifndef __SCENARIO_MAP_VARIANT_UTILITIES_H__
#define __SCENARIO_MAP_VARIANT_UTILITIES_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_text_value_pair_parameter_type
{
    _integer_value = 0,
    _string_id_value,
    _real_range_value,

    k_text_value_pair_parameter_type_count
};

/* ---------- definitions */

class c_map_variant;
class c_game_variant;
struct s_tag_block_definition;
enum e_map_id;

struct s_object_property_value
{
    char flags;
    c_enum_no_init<e_text_value_pair_parameter_type, char, _integer_value, k_text_value_pair_parameter_type_count> type;
    short unused;
    long value;
    long name;
    long description;
    long reserved;
};

struct s_object_property_value_block
{
    long count;
    s_object_property_value * elements;
    s_tag_block_definition const * definition;
};

struct s_object_property_values
{
    long property;
    s_object_property_value_block allowed_values;
};

struct s_object_properties_tag_block_definition
{
    long count;
    s_object_property_values * elements;
    s_tag_block_definition const * definition;
};

class c_game_tag_defense_push_scope
{
public:
    c_game_tag_defense_push_scope(bool enable);
    ~c_game_tag_defense_push_scope(void);

private:
    bool m_previous;
};

/* ---------- prototypes */

extern s_object_properties_tag_block_definition const * get_sandbox_object_property_values(void);
extern long game_engine_get_multiplayer_object_type_name(long object_type_index);

long map_variant_value_pair_get_value_index(long property, long search_value);
long map_variant_value_pair_get_value_index(long property, real search_value);
real map_variant_value_pair_get_real(long property, long value_index);
long map_variant_value_pair_get_integer(long property, long value_index);
long map_variant_value_pair_get_string_id(long property, long value_index);
bool map_variant_compatible_with_game_variant(c_map_variant const * map_variant, c_game_variant const * game_variant);
bool check_multiplayer_object_bitvector_for_map(c_big_flags_typed_no_init<long, 2048> const * object_types, e_map_id map_id);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENARIO_MAP_VARIANT_UTILITIES_H__
