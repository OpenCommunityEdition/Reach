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
enum e_map_id;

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

private:
    unsigned char m_data_00[0x2B0];
    short m_version;
    unsigned char m_data_2B2[0xD9AC - 0x2B2];
};

#endif // __SCENARIO_MAP_VARIANT_H__
