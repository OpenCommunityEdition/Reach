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
    c_condition(void);
    bool is_valid(s_custom_game_engine_definition const * definition) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    bool evaluate(void) const;

private:
    friend class c_trigger;

    unsigned char m_data[0x0E];
    unsigned char m_union_group; // 0xE
    unsigned char m_execute_before_action; // 0xF
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_CONDITIONS_H__
