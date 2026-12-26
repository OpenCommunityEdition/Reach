#ifndef __PROGRESS_H__
#define __PROGRESS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

typedef void (*progress_new_proc)(char const *, void *);
typedef void (*progress_update_proc)(char const *, char const *, long, void *);
typedef void (*progress_done_proc)(char const *, void *);

struct progress_callbacks
{
    progress_new_proc new_proc;
    progress_update_proc update_proc;
    progress_done_proc done_proc;
    void * user_data;
};

struct s_progress_globals
{
    progress_callbacks default_callbacks; // 0x00
    progress_callbacks custom_callbacks;  // 0x10
    bool disable_callbacks;               // 0x20
    unsigned long start_milliseconds;     // 0x24
    bool currently_valid;                 // 0x28
    char description[256];                // 0x29
    long last_progress;                   // 0x12C
    unsigned long last_milliseconds;      // 0x130
};

/* ---------- prototypes */

extern void progress_set_default_callbacks(progress_callbacks const * callbacks);
extern void progress_set_custom_callbacks(progress_callbacks const * callbacks);
extern long progress_update_with_description(long current_amount, long total_amount, char const * optional_description);

extern void progress_disable_callbacks(bool disable);
extern void progress_new(char const * description);
extern long progress_update(long numerator, long denominator);
extern void progress_done(void);

/* ---------- globals */

/* ---------- public code */

#endif // __PROGRESS_H__
