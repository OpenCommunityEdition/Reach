#pragma once
#ifndef __CUI_DEBUG_TEST_H__
#define __CUI_DEBUG_TEST_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void cui_debug_add_global_property_watch(char const * path_string);
void cui_debug_remove_global_property_watch(char const * path_string);
void cui_debug_add_property_watch(char const * path_string);
void cui_debug_remove_property_watch(char const * path_string);
void cui_debug_clear_global_property_watches(void);
void cui_debug_clear_property_watches(void);
void cui_debug_add_global_binding_watch(char const * path_string);
void cui_debug_remove_global_binding_watch(char const * path_string);
void cui_debug_add_binding_watch(char const * path_string);
void cui_debug_remove_binding_watch(char const * path_string);
void cui_debug_clear_global_binding_watches(void);
void cui_debug_clear_binding_watches(void);
void cui_debug_clear_global(void);
void cui_debug_clear(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_DEBUG_TEST_H__
