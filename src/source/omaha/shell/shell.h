#pragma once
#ifndef __SHELL_H__
#define __SHELL_H__

/* ---------- headers */

/* ---------- constants */

enum e_shell_application_type
{
    _shell_application_tool = 0,
    _shell_application_editor = 1,
    _shell_application_type_game = 2,
    k_shell_application_type_count = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

extern void * operator new[](unsigned int size);
extern void operator delete[](void * pointer);

extern e_shell_application_type shell_application_type(void);

/* ---------- globals */

extern bool const g_managed_dll;

/* ---------- public code */

#endif // __SHELL_H__

