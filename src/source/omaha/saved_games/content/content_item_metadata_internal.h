#pragma once
#ifndef __CONTENT_ITEM_METADATA_INTERNAL_H__
#define __CONTENT_ITEM_METADATA_INTERNAL_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

struct s_content_item_history;
struct s_content_item_metadata;
struct s_game_options;

/* ---------- prototypes */

extern unsigned __int64 content_item_metadata_generate_uid(void);
extern void content_item_metadata_set_from_game_options(s_content_item_metadata * metadata, s_game_options const * options);
extern void content_item_metadata_set_from_current_game_options(s_content_item_metadata * metadata);
extern void content_item_metadata_initialize_history(s_content_item_history * history, e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_ITEM_METADATA_INTERNAL_H__

