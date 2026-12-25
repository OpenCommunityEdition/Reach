#pragma once
#ifndef __QUICK_PREVIEW_H__
#define __QUICK_PREVIEW_H__

/* ---------- headers */

/* ---------- constants */

enum e_quick_preview_status
{
    _quick_preview_status_sync_begin = 10,
    _quick_preview_status_sync_end = 11,
};

/* ---------- definitions */

class c_quick_preview
{
public:
    static void set_status(e_quick_preview_status status);

    static void begin(void)
    {
        set_status(_quick_preview_status_sync_begin);
    }

    static void end(void)
    {
        set_status(_quick_preview_status_sync_end);
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __QUICK_PREVIEW_H__

