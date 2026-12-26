#pragma once
#ifndef __MEGALOGAMENGINE_MAP_OBJECTS_H__
#define __MEGALOGAMENGINE_MAP_OBJECTS_H__

/* ---------- headers */

#include "blamlib\megalogamengine_object_type_reference.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_maximum_megalo_object_filters = 16,
};

enum e_filter_parameters
{
    _filter_parameter_object_type = 0,
    _filter_parameter_team,
    _filter_parameter_user_data,
    k_filter_parameter_count
};

enum e_object_team_filter
{
    _object_team_filter_none = -1,
    _object_team_filter_any = 9,
    k_object_team_filter_count = 11
};

/* ---------- definitions */

enum e_multiplayer_team_designator;
enum e_object_type;

class c_bitstream;
struct s_object_placement_data;
struct s_scenario_multiplayer_object_properties;
struct s_scenario_object;

class c_object_filter
{
public:
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool object_matches_filter(long object_index) const;
    long get_label_string_index(void) const
    {
        return m_label_string_index;
    }
    void set_label_string_index(long label_string_index)
    {
        m_label_string_index = label_string_index;
    }
    void initialize(void);
    char const * get_label_string(void) const;
    bool scenario_object_matches_filter(long object_definition_index, e_object_type object_type, long scenario_object_index, s_scenario_object const * scenario_object, s_scenario_multiplayer_object_properties const * multiplayer_properties) const;
    bool object_placement_data_matches_filter(s_object_placement_data const * placement_data) const;
    bool satisfied_by_map_variant(class c_game_engine_custom_variant const * custom_variant, class c_map_variant const * map_variant) const;

private:
    bool test_label_filter(long label_index) const;
    bool test_label_filter(char const * label, long label_length) const;
    bool test_type_filter(long object_definition_index) const;
    bool test_user_data_filter(long user_data) const;
    bool test_team_filter(e_multiplayer_team_designator team_designator) const;

    long m_label_string_index;
    union
    {
    unsigned char m_data_4[0x10 - 0x4];
        struct
        {
            c_object_type_reference m_object_type;
            short m_user_data;
            c_enum_no_init<e_object_team_filter, char, _object_team_filter_none, k_object_team_filter_count> m_team;
            c_flags_no_init<e_filter_parameters, unsigned char, k_filter_parameter_count> m_valid_parameters;
            short m_minimum;
        };
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_MAP_OBJECTS_H__
