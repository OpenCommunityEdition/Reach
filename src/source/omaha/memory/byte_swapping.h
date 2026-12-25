#pragma once
#ifndef __BYTE_SWAPPING_H__
#define __BYTE_SWAPPING_H__

/* ---------- headers */

/* ---------- constants */

enum e_byte_order
{
    _byte_order_little_endian = 0,
    _byte_order_big_endian = 1,
    _byte_order_middle_endian = 2,
};

enum
{
    _1byte = 1,
    _2byte = -2,
    _4byte = -4,
    _8byte = -8,
    _begin_bs_array = -100,
    _end_bs_array = -101,
    _extern_bs_code = -102,
};

/* ---------- macros */

#define BYTE_SWAP_DEFINITION(type, count, ...) \
    template<> long const c_byte_swap_traits<type>::g_bs_codes_internal[] = { _begin_bs_array, count, __VA_ARGS__, _end_bs_array }; \
    template<> byte_swap_definition c_byte_swap_traits<type>::g_bs_definition_internal = { #type, sizeof(type), c_byte_swap_traits<type>::g_bs_codes_internal, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, __LINE__, 'bysw', false }; \
    template<> byte_swap_definition * c_byte_swap_traits<type>::g_bs_definition = c_byte_swap_traits<type>::get_bs_definition()

#define EXTERN_BYTE_SWAP_CODE(type) _extern_bs_code, reinterpret_cast<long>(&c_byte_swap_traits<type>::g_bs_definition_internal)

/* ---------- definitions */

struct byte_swap_definition
{
    char const * name;
    long size;
    long const * codes;
    char const * file;
    long line;
    unsigned long signature;
    bool verified;
};

/* ---------- prototypes */

extern e_byte_order byte_swap_get_runtime_byte_order(void);
extern void byte_swap_data_explicit(char const * name, long size, long const * codes, long data_count, void * data);
extern long byte_swap_codes_size(char const * name, long const * codes);
extern void byte_swap_data(byte_swap_definition * definition, void * data, long data_count);
extern void byte_swap_memory(void * memory, long count, long code);
extern byte_swap_definition * byte_swap_definition_verify(byte_swap_definition * definition);
extern void _byte_swap_data(byte_swap_definition * definition, void * data, long const * codes, long * total_size, long * code_count);

template<typename t_type>
class c_byte_swap_traits
{
public:
    static byte_swap_definition * get_bs_definition(void)
    {
        return byte_swap_definition_verify(&g_bs_definition_internal);
    }

    static byte_swap_definition * g_bs_definition;
    static byte_swap_definition g_bs_definition_internal;
    static long const g_bs_codes_internal[];
};

template<>
class c_byte_swap_traits<unsigned long>
{
public:
    static byte_swap_definition * g_bs_definition;
};

template<typename t_type>
void byte_swap_type(t_type * data, long count)
{
    byte_swap_data(c_byte_swap_traits<t_type>::g_bs_definition, data, count);
}

/* ---------- globals */

extern byte_swap_definition byte_bs_definition;
extern byte_swap_definition word_bs_definition;
extern byte_swap_definition long_bs_definition;

/* ---------- public code */

#endif // __BYTE_SWAPPING_H__
