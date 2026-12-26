#pragma once
#ifndef __SYSTEM_OS_INTERFACE_H__
#define __SYSTEM_OS_INTERFACE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

typedef void (*system_halt_function)(void);

/* ---------- prototypes */

void system_register_halt_function(system_halt_function const halt_function);
system_halt_function system_get_halt_function(void);

/* ---------- globals */

/* ---------- public code */

#endif // __SYSTEM_OS_INTERFACE_H__

