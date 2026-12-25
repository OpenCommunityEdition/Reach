#pragma once
#ifndef __LEVELS_H__
#define __LEVELS_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_language;

/* ---------- definitions */

enum e_map_id;

struct s_level_datum
{
    unsigned char m_data_000[0x35C];
    c_big_flags_typed_no_init<long, 2048> multiplayer_object_types; // 0x35C
    unsigned char m_data_45C[0x470 - 0x45C];
};

/* ---------- prototypes */

extern bool levels_try_and_get_multiplayer_map(e_map_id map_id, s_level_datum * level);
extern e_language levels_get_disk_language(void);

/* ---------- globals */

/* ---------- public code */

#endif // __LEVELS_H__

