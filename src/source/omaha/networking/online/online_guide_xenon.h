#pragma once
#ifndef __ONLINE_GUIDE_XENON_H__
#define __ONLINE_GUIDE_XENON_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void online_guide_initialize(void);
extern void online_guide_dispose(void);
extern void online_guide_update(void);

extern bool online_guide_show_sign_in_ui(long user_count, unsigned long flags);
extern void online_guide_show_damaged_media_ui(void);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_GUIDE_XENON_H__

