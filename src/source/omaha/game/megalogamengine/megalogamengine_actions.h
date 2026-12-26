#pragma once
#ifndef __MEGALOGAMENGINE_ACTIONS_H__
#define __MEGALOGAMENGINE_ACTIONS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

class c_action
{
public:
    c_action(void);
    bool is_valid(s_custom_game_engine_definition const * definition) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void execute(void) const;

private:
    unsigned char m_data[0x14];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_ACTIONS_H__
