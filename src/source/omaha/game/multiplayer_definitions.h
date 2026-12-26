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

