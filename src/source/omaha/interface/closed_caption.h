#pragma once
#ifndef __CLOSED_CAPTION_H__
#define __CLOSED_CAPTION_H__

/* ---------- headers */

#include "omaha\text\draw_string.h"

/* ---------- constants */

enum
{
    k_maximum_number_of_caption_entries = 5,
    k_caption_maximum_lifetime_milliseconds = 5000,
    k_caption_fade_time_milliseconds = 1500,
    k_caption_non_fade_lifetime_milliseconds = k_caption_maximum_lifetime_milliseconds - k_caption_fade_time_milliseconds,
    k_caption_line_spacing_pixels = 2,
};

/* ---------- definitions */

struct s_caption_entry
{
    enum e_caption_entry_flags
    {
        _caption_valid_bit = 0,
        _caption_is_dialog_bit,
        k_number_of_caption_entry_flags,
    };

    short flags;
    short vertical_position;
    long sound_definition_index;
    unsigned long entry_time_milliseconds;
};

struct s_closed_caption_globals
{
    enum e_caption_globals_flags
    {
        _caption_active_bit = 0,
        k_number_of_caption_globals_flags,
    };

    long flags;
    e_font_id font;
    e_text_justification justification;
    s_caption_entry entries[k_maximum_number_of_caption_entries];
};

/* ---------- prototypes */

extern void closed_caption_initialize(void);
extern void closed_caption_initialize_for_new_map(void);
extern void closed_caption_dispose_from_old_map(void);
extern void closed_caption_dispose(void);
extern void closed_caption_enable(bool enable);
extern bool closed_caption_enabled(void);
extern void closed_caption_add_caption(long sound_definition_index, bool sound_is_dialog);
extern void closed_caption_reset(void);
extern void closed_caption_update(void);
extern void closed_caption_render(void);
extern void closed_caption_test_add_line(bool sound_is_dialog);

/* ---------- globals */

/* ---------- public code */

#endif // __CLOSED_CAPTION_H__

