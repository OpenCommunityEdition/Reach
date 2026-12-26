#pragma once
#ifndef __GAME_ENGINE_DISPLAY_H__
#define __GAME_ENGINE_DISPLAY_H__

/* ---------- headers */

/* ---------- constants */

enum e_utf32
{
    _utf32_round_time_remaining = 0xE425
};

/* ---------- definitions */

/* ---------- prototypes */

extern void game_engine_parse_utf_character(e_utf32 character, wchar_t * buffer, long buffer_length);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_DISPLAY_H__

