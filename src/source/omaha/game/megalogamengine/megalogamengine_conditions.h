#pragma once
#ifndef __MEGALOGAMENGINE_CONDITIONS_H__
#define __MEGALOGAMENGINE_CONDITIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

class c_condition
{
public:
    bool is_valid(s_custom_game_engine_definition const * definition) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    unsigned char m_data[0x10];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_CONDITIONS_H__
