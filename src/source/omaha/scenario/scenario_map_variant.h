#ifndef __SCENARIO_MAP_VARIANT_H__
#define __SCENARIO_MAP_VARIANT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

enum
{
    k_map_variant_version = 31
};

/* ---------- definitions */

class c_bitstream;
struct s_content_item_metadata;
enum e_map_id;
struct s_variant_object_datum;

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

private:
    unsigned char m_data_00[0x2B0];
    short m_version;
    unsigned char m_data_2B2[2];
    e_map_id m_map_id;
    unsigned char m_data_2B8[0xD9AC - 0x2B8];
};

struct s_variant_multiplayer_object_properties_definition
{
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);

    unsigned short flags; // 0x0
    unsigned char data_02[0x14 - 0x2];
    short team; // 0x14
    unsigned char data_16[0x1C - 0x16];
};

struct s_variant_object_datum
{
    unsigned char data_00[0x02];
    short definition_index; // 0x2
    unsigned char data_04[0x2E - 0x04];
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
