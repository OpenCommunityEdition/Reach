#ifndef __SCENARIO_MAP_VARIANT_H__
#define __SCENARIO_MAP_VARIANT_H__
#pragma once

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\objects\multiplayer_game_objects_boundary.h"
#include "omaha\game\megalogamengine\string_table.h"
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_map_variant.h"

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
    _variant_placement_is_shortcut_bit = 4,
    _variant_placement_hide_unless_required_bit = 5,
    _variant_placement_fixed_bit = 6,
    _variant_placement_phased_bit = 7,
    k_variant_placement_flag_count = 8
};

enum e_variant_object_placement_flags
{
    _variant_object_placement_occupied_slot_bit = 0,
    k_variant_object_placement_flag_count = 2
};

enum e_simulation_map_variant_update_flags
{
    _simulation_map_variant_update_multiplayer_properties_bit = 0,
    _simulation_map_variant_update_position_bit = 1,
    _simulation_map_variant_update_object_bit = 2,
    k_simulation_map_variant_update_flag_count
};

enum
{
    k_number_of_map_variant_simulation_entities = 31,
    k_number_of_map_variant_slots_per_simulation_entity = 21,
};

/* ---------- definitions */

class c_bitstream;
struct s_content_item_metadata;
enum e_map_id;
struct s_variant_object_datum;
struct s_map_variant_palette_entry;
struct s_variant_placement_flags_string_resolver;
struct s_variant_object_placement_flags_string_resolver;
struct s_multiplayer_object_type_string_resolver;
struct s_multiplayer_team_designator_string_resolver;
enum e_multiplayer_object_type;
enum e_multiplayer_team_designator;
enum e_object_type;

struct s_variant_quota
{
    unsigned char minimum_count; // 0x0
    unsigned char maximum_count; // 0x1
    unsigned char placed_on_map; // 0x2
};

struct s_variant_placement_flags_string_resolver
{
    static void to_string(e_variant_placement_flags value, c_static_string<64> * buffer);
};

class c_map_variant
{
public:
    c_map_variant(void);
    ~c_map_variant(void);
    bool validate(void);
    bool is_valid(void) const;
    bool validate(e_map_id map_id);
    e_map_id get_map_id(void) const;
    short get_version(void) const { return m_version; }
    bool is_equal_to(c_map_variant const * other) const;
    void encode(c_bitstream * bitstream) const;
    bool decode(c_bitstream * bitstream);
    bool lossily_compare_to(c_map_variant * other);
    void rebuild_from(c_map_variant const * other);
    wchar_t const * get_name(void) const;
    wchar_t const * get_description(void) const;
    void set_name(wchar_t const * name);
    s_content_item_metadata * get_metadata(void);
    void set_metadata(s_content_item_metadata const * metadata);
    unsigned __int64 get_unique_id(void) const;
    bool is_built_from_scenario(void) const;
    void create_default(e_map_id map_id);
    void unregister_all_objects(void);
    void reregister_all_objects(void);
    void recover_from_promotion_to_simulation_authority(void);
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
    long get_variant_object_definition_index(long variant_object_index, long * out_quota_index) const;
    long get_display_name_from_object_definition_index(long object_definition_index) const;
    void get_variant_object_spawn_location(long variant_object_index, real_point3d * position, vector3d * forward, vector3d * up);
    float get_budget_fraction(long * out_spent_budget, long * out_maximum_budget) const;
    void recalculate_budget(void);
    void recalculate_quota(long quota_index, bool adjust_maximum);
    void set_client_spent_budget(long spent_budget);
    void show_helpers(bool show);

    bool is_showing_helpers(void)
    {
        return m_showing_helpers;
    }
    long find_megalo_label_string(char const * label_string);

    void set_chunk_simulation_object_glue_index(long chunk, long simulation_object_glue_index)
    {
        assert_tag_debug_untracked_jul_11_2011(329, VALID_INDEX(chunk, k_number_of_map_variant_simulation_entities));
        m_chunk_simulation_object_glue_indices[chunk] = simulation_object_glue_index;
    }

    long get_chunk_simulation_object_glue_index(long chunk)
    {
        assert_tag_debug_untracked_jul_11_2011(330, VALID_INDEX(chunk, k_number_of_map_variant_simulation_entities));
        return m_chunk_simulation_object_glue_indices[chunk];
    }

private:
    friend class c_debug_menu_item_type_sandbox_megalo_label;
    friend class c_object_filter;
    typedef s_static_array<s_variant_object_datum, k_maximum_map_variant_objects> t_variant_objects;

    unsigned char m_data_00[0x2B0];
    short m_version;
    unsigned char m_data_2B2[2];
    e_map_id m_map_id;
    unsigned char m_data_2B8[0x2D8 - 0x2B8];
    bool m_showing_helpers; // 0x2D8
    union
    {
    unsigned char m_data_2D9[0xD930 - 0x2D9];
#pragma pack(push, 1)
        struct
        {
            unsigned char m_data_before_labels[0x2E4 - 0x2D9];
            c_single_language_string_table<256, 4096> m_megalo_labels; // 0x2E4
        };
#pragma pack(pop)
        struct
        {
            unsigned char m_data_before_variant_objects[0x14EC - 0x2D9];
            unsigned char m_variant_objects[0x4C * k_maximum_map_variant_objects]; // 0x14EC
        };
    };
    s_static_array<long, k_number_of_map_variant_simulation_entities> m_chunk_simulation_object_glue_indices; // 0xD930
};

struct s_variant_multiplayer_object_properties_definition
{
    s_variant_multiplayer_object_properties_definition(void)
    {
        initialize_to_default();
    }

    void initialize_to_default(void);
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);

#pragma pack(push, 1)
    union
    {
        struct
        {
    unsigned short flags; // 0x0
    unsigned char data_02[0x10 - 0x2];
        };
        struct
        {
            float width_or_radius;
            float box_length;
            float positive_height;
            float negative_height;
        };
    };
#pragma pack(pop)
    c_multiplayer_object_boundary_shape boundary_shape; // 0x10
    union
    {
    unsigned char data_11[0x12 - 0x11];
        char spawn_order; // 0x11
        char user_data;
    };
    unsigned char spawn_time_in_seconds; // 0x12
    c_enum<e_multiplayer_object_type, char, 0, 28, s_multiplayer_object_type_string_resolver> type; // 0x13
    union
    {
    short team; // 0x14
        short megalo_label_index;
    };
    c_flags<e_variant_placement_flags, unsigned char, k_variant_placement_flag_count, s_variant_placement_flags_string_resolver> placement_flags; // 0x16
    c_enum<e_multiplayer_team_designator, char, -1, 9, s_multiplayer_team_designator_string_resolver> team_designator; // 0x17
    union
    {
    unsigned char data_18[0x1C - 0x18];
        struct
        {
            unsigned char data_18_before_color[2];
            char primary_change_color_index;
        };
    };
};

struct s_variant_object_datum
{
    s_variant_object_datum(void)
    {
        initialize_to_default();
    }

    void initialize_to_default(void)
    {
        memset(this, 0, sizeof(*this));
        definition_index = -1;
        helper_object_index = -1;
        spawn_relative_to = -1;
        multiplayer_properties.initialize_to_default();
    }

    c_flags<e_variant_object_placement_flags, unsigned short, k_variant_object_placement_flag_count, s_variant_object_placement_flags_string_resolver> flags; // 0x0
    short definition_index; // 0x2
    long helper_object_index; // 0x4
    real_point3d position; // 0x8
    vector3d forward; // 0x14
    vector3d up; // 0x20
    short spawn_relative_to; // 0x2C
    unsigned char object_type; // 0x2E
    unsigned char data_2F[0x30 - 0x2F];
    s_variant_multiplayer_object_properties_definition multiplayer_properties; // 0x30
};

/* ---------- prototypes */

extern c_map_variant * game_engine_get_runtime_map_variant(void);
extern c_map_variant * game_engine_try_and_get_runtime_map_variant(void);
extern struct s_scenario_multiplayer_object_properties const * scenario_multiplayer_object_properties_try_and_get(e_object_type object_type, long scenario_datum_index);

/* ---------- public code */

inline unsigned __int64 c_map_variant::get_unique_id(void) const
{
    return *reinterpret_cast<unsigned __int64 const *>(m_data_00 + 8);
}

inline e_map_id c_map_variant::get_map_id(void) const
{
    return m_map_id;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")


extern char const * const k_shipping_map_variants_directory;
extern char const * const k_shipping_map_variants_search_spec;

#endif // __SCENARIO_MAP_VARIANT_H__

extern char const * const k_shipping_map_variants_extension;
