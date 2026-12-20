#pragma once
#ifndef __STACK_WALK_WINDOWS_H__
#define __STACK_WALK_WINDOWS_H__

/* ---------- headers */

#include <xtl.h>
#include "omaha\tag_files\files.h"

/* ---------- constants */

enum
{
    k_max_stack_depth = 256,
};

/* ---------- definitions */

struct debug_symbol
{
    unsigned long address;
    long name_offset;
    long line_number;
};

struct debug_symbol_table
{
    long number_of_symbols;
    debug_symbol * symbols;
    long string_storage_size;
    char * strings;
};

struct s_stack_walk_globals
{
    bool initialized;
    bool map_file_not_found;
    bool map_file_failed_to_load;
    char code_map_name[256];
    debug_symbol_table default_symbol_table;
    bool disregard_symbol_names;
};

struct s_section_entry
{
    char name[16];
    void * base_address;
};

struct s_section_table
{
    long count;
    s_section_entry * sections;
    long section_map_count;
    long * section_map;
};

/* ---------- prototypes */

extern void stack_walk_initialize(void);
extern void stack_walk_dispose(void);
extern void stack_walk_disregard_symbol_names(bool disregard);
extern void stack_walk(short levels_to_ignore);
extern void stack_walk_to_tty(short levels_to_ignore);
extern void stack_walk_to_file(s_file_reference * file, short levels_to_ignore);
extern void stack_walk_to_buffer(short levels_to_ignore, long max_levels, unsigned long * out_addresses);
extern void stack_walk_with_context(s_file_reference * file, short levels_to_ignore, CONTEXT * context);
extern void stack_walk_with_context_tty(short levels_to_ignore, CONTEXT * context, void * extra);
extern void stack_walk_with_context_common(s_file_reference * file, short levels_to_ignore, CONTEXT * context, void * extra);
extern void stack_walk_with_context_internal(s_file_reference const * file, short levels_to_ignore, CONTEXT * context, void * extra, long max_levels, unsigned long * out_addresses, long * out_levels);
extern void stack_output(long number_of_levels, s_file_reference * file, unsigned long const * routine_addresses, long levels_dumped, bool print_to_tty);
extern void stack_walk_print_internal(s_file_reference * file, CONTEXT * context, long levels, unsigned long const * addresses, bool print_to_tty);
extern void stack_walk_print(s_file_reference * file, CONTEXT * context, long levels, unsigned long const * addresses);
extern void stack_walk_print_tty(CONTEXT * context, long levels, unsigned long const * addresses);
extern void try_and_load_symbol_file(char const * map_filename, char const * smp_filename, debug_symbol_table * out_symbol_table);
extern bool load_symbol_table(char const * filename, debug_symbol_table * out_symbol_table);
extern int symbol_sort_proc(void const * a, void const * b);
extern "C" void UnDecSymbol(char const * mangled_name, char * out_buffer, int buffer_size, unsigned long flags);
extern void free_symbol_table(debug_symbol_table * symbol_table);
extern char const * symbol_name_from_address(unsigned long address, debug_symbol_table const * symbol_table, long * out_offset);
extern unsigned long base_address_from_symbol_name(char const * name, debug_symbol_table const * symbol_table);
extern bool initialize_section_table(void);
extern void dispose_section_table(void);
extern void initialize_stack_walk_no_context(void);
extern void initialize_stack_walk_with_context(CONTEXT * context);
extern void walk_stack(unsigned long * out_levels_dumped, unsigned long max_levels, unsigned long levels_to_ignore, void * extra, unsigned long * out_routine_addresses);
extern long find_symbol_by_name(debug_symbol_table const * symbol_table, char const * name);
extern long find_symbol_offset(void * address);
extern unsigned long offset_from_section(unsigned long section_index);

/* ---------- globals */

/* ---------- public code */

#endif // __STACK_WALK_WINDOWS_H__
