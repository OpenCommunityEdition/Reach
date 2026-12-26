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

class c_bitstream;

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
    bool satisfied_by_map_variant(class c_game_engine_custom_variant const * custom_variant, class c_map_variant const * map_variant) const;

private:
    long m_label_string_index;
    unsigned char m_data_4[0x10 - 0x4];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_MAP_OBJECTS_H__
