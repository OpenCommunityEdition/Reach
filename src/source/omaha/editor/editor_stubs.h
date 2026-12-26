#pragma once
#ifndef __EDITOR_STUBS_H__
#define __EDITOR_STUBS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool game_in_editor(void);
extern bool editor_input_inhibited(void);
extern void editor_prepare_for_tag_reload(bool map_reset);
extern void editor_handle_tag_reload(bool map_reset);

/* ---------- globals */

/* ---------- public code */

#endif // __EDITOR_STUBS_H__

