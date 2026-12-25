#pragma once
#ifndef __MEGALOGAMENGINE_TRIGGER_H__
#define __MEGALOGAMENGINE_TRIGGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

class c_trigger
{
public:
    bool is_valid(s_custom_game_engine_definition const * definition) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    unsigned char m_data[0x0C];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_TRIGGER_H__
