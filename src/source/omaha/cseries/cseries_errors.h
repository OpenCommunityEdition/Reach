#pragma once
#ifndef __CSERIES_ERRORS_H__
#define __CSERIES_ERRORS_H__

/* ---------- headers */

/* ---------- constants */

long const k_maximum_fatal_error_callbacks = 32;

/* ---------- definitions */

struct s_fatal_error_callbacks
{
    long count;
    void (*callbacks[k_maximum_fatal_error_callbacks])(void);
};

/* ---------- prototypes */

extern void errors_initialize(void);
extern void errors_dispose(void);
extern bool errors_add_fatal_error_callback(void (*callback)(void));
extern void call_fatal_error_callbacks(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CSERIES_ERRORS_H__

