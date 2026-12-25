#pragma once
#ifndef __PLAYER_APPEARANCE_H__
#define __PLAYER_APPEARANCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_player_appearance
{
    unsigned char m_data[0x28];
};

/* ---------- prototypes */

extern bool player_appearance_valid(s_player_appearance const * appearance);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_APPEARANCE_H__
