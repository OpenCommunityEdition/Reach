#pragma once
#ifndef __MULTIPLAYER_DEFINITIONS_H__
#define __MULTIPLAYER_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MULTIPLAYER_GLOBALS_DEFINITION_TAG = 'mulg',
};

/* ---------- definitions */

struct s_multiplayer_universal_globals_definition
{
    unsigned char m_pad[0x2c];
    s_tag_reference multiplayer_text;
    unsigned char m_pad2[0x20];
};

struct s_multiplayer_runtime_globals_definition
{
    s_tag_reference editor_biped_reference; // 0x0
    s_tag_reference editor_helper_reference; // 0x10
    s_tag_reference flag_reference; // 0x20
    s_tag_reference ball_reference; // 0x30
    s_tag_reference bomb_reference; // 0x40
    s_tag_reference influence_area_reference; // 0x50
    unsigned char pad_060[0x104 - 0x60];
    s_tag_reference multiplayer_intro_message[5]; // 0x104, by e_game_engine_type
    unsigned char pad_154[0x1D4 - 0x154];
};

struct s_multiplayer_globals_definition
{
    s_tag_block universal;
    s_tag_block runtime;
};

/* ---------- prototypes */

extern void multiplayer_globals_clean_for_mainmenu(s_multiplayer_globals_definition * multiplayer_globals);

/* ---------- globals */

/* ---------- public code */

#endif // __MULTIPLAYER_DEFINITIONS_H__

