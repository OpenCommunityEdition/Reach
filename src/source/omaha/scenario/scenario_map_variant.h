#ifndef __SCENARIO_MAP_VARIANT_H__
#define __SCENARIO_MAP_VARIANT_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"

/* ---------- constants */

enum
{
    k_map_variant_version = 31
};

enum
{
    k_maximum_map_variant_objects = 651,
    k_map_variant_chunk_count = 31
};

enum e_variant_placement_flags
{
    _variant_placement_fixed_bit = 6,
    _variant_placement_phased_bit = 7,
    k_variant_placement_flag_count = 8
};

enum e_simulation_map_variant_update_flags
{
    _simulation_map_variant_update_multiplayer_properties_bit = 0,
    _simulation_map_variant_update_position_bit = 1,
    _simulation_map_variant_update_object_bit = 2,
    k_simulation_map_variant_update_flag_count
};

/* ---------- definitions */

class c_bitstream;
struct s_content_item_metadata;
enum e_map_id;
struct s_variant_object_datum;
struct s_map_variant_palette_entry;
struct s_variant_placement_flags_string_resolver;
enum e_object_type;

struct s_variant_quota
{
    unsigned char minimum_count; // 0x0
    unsigned char maximum_count; // 0x1
    unsigned char placed_on_map; // 0x2
};

class c_map_variant
{
public:
    c_map_variant(void);
    ~c_map_variant(void);
    bool validate(void);
    bool validate(e_map_id map_id);
    e_map_id get_map_id(void) const;
    short get_version(void) const { return m_version; }
    bool is_equal_to(c_map_variant const * other) const;
    void encode(c_bitstream * bitstream) const;
    bool decode(c_bitstream * bitstream);
    bool lossily_compare_to(c_map_variant * other);
    void rebuild_from(c_map_variant const * other);
    wchar_t const * get_name(void) const;
    void set_name(wchar_t const * name);
    s_content_item_metadata * get_metadata(void);
    unsigned __int64 get_unique_id(void) const;
    bool is_built_from_scenario(void) const;
    void create_default(e_map_id map_id);
    s_variant_object_datum const * get_variant_object_datum(long variant_object_index) const;
    bool get_built_in(void) const;
    char const * get_megalo_label_string(long label_index) const;

    static bool collect_object_type(e_object_type object_type);
    void update(void);
    void initialize_from_loaded_scenario(void);
    void reset_objects(void);
    bool get_variant_object_datum(long variant_object_index, s_variant_object_datum * datum) const;
    void set_variant_object_datum(long variant_object_index, s_variant_object_datum const * datum);
    void set_object_transform_from_variant_if_appropriate(long object_index) const;
    void clamp_position_to_scenario_bounds(real_point3d * position) const;
    void snapshot_object_position(long object_index);
    long add_new_object(long palette_index, long palette_entry_index, long variant_index, real_point3d const * position);
    long create_object(long variant_object_index, bool creating_new_object) const;
    void remove_object(long variant_object_index);
    void remove_all_objects_of_type(long quota_index, long variant_index, long label_index);
    long find_quota_index(long object_definition_index) const;
    long find_quota_index_from_palette_indices(long palette_index, long palette_entry_index) const;
    void get_palette_indices_from_quota_index(long quota_index, long * palette_index, long * palette_entry_index) const;
    s_map_variant_palette_entry const * get_palette_entry_from_quota_index(long quota_index) const;
    s_variant_quota const * get_object_quota_datum(long quota_index) const;
    s_variant_quota * get_writable_object_quota_datum(long quota_index);
    float get_budget_fraction(long * out_spent_budget, long * out_maximum_budget) const;
    void recalculate_budget(void);
    void recalculate_quota(long quota_index, bool adjust_maximum);
    void set_client_spent_budget(long spent_budget);
    long get_chunk_simulation_object_glue_index(long chunk_index);
    void show_helpers(bool show);

    bool is_showing_helpers(void)
    {
        return m_showing_helpers;
    }
    long find_megalo_label_string(char const * label_string);

private:
    unsigned char m_data_00[0x2B0];
    short m_version;
    unsigned char m_data_2B2[2];
    e_map_id m_map_id;
    unsigned char m_data_2B8[0x2D8 - 0x2B8];
    bool m_showing_helpers; // 0x2D8
    unsigned char m_data_2D9[0xD9AC - 0x2D9];
};

struct s_variant_multiplayer_object_properties_definition
{
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);

    unsigned short flags; // 0x0
    unsigned char data_02[0x10 - 0x2];
    c_multiplayer_object_boundary_shape boundary_shape; // 0x10
    unsigned char data_11[0x14 - 0x11];
    short team; // 0x14
    c_flags<e_variant_placement_flags, unsigned char, k_variant_placement_flag_count, s_variant_placement_flags_string_resolver> placement_flags; // 0x16
    unsigned char data_17[0x1C - 0x17];
};

struct s_variant_object_datum
{
    unsigned char data_00[0x02];
    short definition_index; // 0x2
    long helper_object_index; // 0x4
    real_point3d position; // 0x8
    vector3d forward; // 0x14
    vector3d up; // 0x20
    unsigned char data_2C[0x2E - 0x2C];
    unsigned char object_type; // 0x2E
    unsigned char data_2F[0x30 - 0x2F];
    s_variant_multiplayer_object_properties_definition multiplayer_properties; // 0x30
};

/* ---------- prototypes */

extern c_map_variant * game_engine_get_runtime_map_variant(void);

/* ---------- public code */

inline e_map_id c_map_variant::get_map_id(void) const
{
    return m_map_id;
}

#endif // __SCENARIO_MAP_VARIANT_H__
