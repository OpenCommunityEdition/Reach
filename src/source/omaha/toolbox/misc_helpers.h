#pragma once
#ifndef __MISC_HELPERS_H__
#define __MISC_HELPERS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

char const *path_remove_all_parent_directories(char const *original_path);
char const *path_add_parent_directory(char const *original_path, char const *stripped_path);
char const *path_get_name_with_parent_directories(char const *path, long parent_directory_count);

/* ---------- globals */

/* ---------- public code */

#endif // __MISC_HELPERS_H__

