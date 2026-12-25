#pragma once
#ifndef __RUNTIME_STATE_H__
#define __RUNTIME_STATE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void * runtime_state_malloc_verbose(char const * file, long line, char const * name, char const * type, long size);

/* ---------- globals */

extern class c_allocation_interface * g_runtime_state_allocation;

/* ---------- public code */

#endif // __RUNTIME_STATE_H__
