#pragma once
#ifndef __MEGALOGAMENGINE_STATISTICS_H__
#define __MEGALOGAMENGINE_STATISTICS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

class c_megalo_game_statistic
{
public:
    bool is_valid(void) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    unsigned char m_data[0x04];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_STATISTICS_H__
