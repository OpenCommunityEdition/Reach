#pragma once
#ifndef __MEGALOGAMENGINE_MAP_OBJECTS_H__
#define __MEGALOGAMENGINE_MAP_OBJECTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

class c_object_filter
{
public:
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool object_matches_filter(long object_index) const;
    bool satisfied_by_map_variant(class c_game_engine_custom_variant const * custom_variant, class c_map_variant const * map_variant) const;

private:
    unsigned char m_data[0x10];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_MAP_OBJECTS_H__
