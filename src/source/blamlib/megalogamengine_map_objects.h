#pragma once
#ifndef __MEGALOGAMENGINE_MAP_OBJECTS_H__
#define __MEGALOGAMENGINE_MAP_OBJECTS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    k_maximum_megalo_object_filters = 16,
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
    long m_label_string_index;
    unsigned char m_data_4[0x10 - 0x4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_MAP_OBJECTS_H__
