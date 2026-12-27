#pragma once
#ifndef __FONT_CACHE_H__
#define __FONT_CACHE_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\hash_table.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\main\console.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\font_group.h"

/* ---------- constants */

enum e_font_cache_flags
{
    _font_cache_block_bit = 0,
    _font_cache_load_bit = 1,
    _font_cache_predicted_bit = 2,
    k_font_cache_flag_count = 3,
};

enum e_font_cache_status_line
{
    _font_cache_status_line_characters_locked = 0,
    _font_cache_status_line_data_locked,
    _font_cache_status_line_predicted_characters,
    k_font_cache_status_line_count,
};

enum e_character_status
{
    _character_status_invalid = 0,
    _character_status_loading,
    _character_status_ready,
    k_character_status_count,
};

enum e_character_data_index
{
    _character_data_index_none = -1,
};

enum e_utf32;
enum e_font_id;
struct s_lruv_cache;

/* ---------- definitions */

typedef c_flags<e_font_cache_flags, unsigned long, k_font_cache_flag_count> c_font_cache_flags;

struct s_font_cache_globals
{
    long time;
    c_status_line font_cache_status_lines[k_font_cache_status_line_count];
    s_data_array * predicted_data;
    c_hash_table<e_character_data_index, unsigned long> character_hash_table;
    s_lruv_cache * character_cache;
    void * character_base_address;
};

struct s_font_cache_predicted_datum
{
    short identifier;
    unsigned long character_id_key;
};

struct s_character_datum
{
    unsigned long key;
    long last_used_time;
    long hardware_block_index;
    s_font_character character;
};

struct s_character_iterator
{
    s_data_iterator iterator;
};

class c_font_cache_base
{
public:
    virtual long character_data_get_hardware_block_index(e_character_data_index character_data_index) = 0;
    virtual void character_data_set_hardware_block_index(e_character_data_index character_data_index, long index) = 0;
    virtual void character_data_hardware_block_touched(e_character_data_index character_data_index) = 0;
    virtual bool get_pixels(unsigned long character_key, e_character_data_index character_data_index, s_font_character const * character, s_static_array<unsigned short, 16384> * pixel_buffer) = 0;
    virtual bool character_predict(e_font_id font_id, e_utf32 character) = 0;
    virtual bool character_load(e_font_id font, e_utf32 character, bool blocking, unsigned long * out_character_key, e_character_data_index * out_character_data_index, s_font_character const ** out_character) = 0;
};

class c_font_cache_scope_lock
{
public:
    c_font_cache_scope_lock(void);
    ~c_font_cache_scope_lock(void);

private:
    bool m_master_lock;
};

class c_font_cache_mt_safe : public c_font_cache_base
{
public:
    c_font_cache_mt_safe(void);
    ~c_font_cache_mt_safe(void);

    virtual long character_data_get_hardware_block_index(e_character_data_index character_data_index);
    virtual void character_data_set_hardware_block_index(e_character_data_index character_data_index, long index);
    virtual void character_data_hardware_block_touched(e_character_data_index character_data_index);
    virtual bool get_pixels(unsigned long character_key, e_character_data_index character_data_index, s_font_character const * character, s_static_array<unsigned short, 16384> * pixel_buffer);
    virtual bool character_predict(e_font_id font_id, e_utf32 character);
    virtual bool character_load(e_font_id font, e_utf32 character, bool blocking, unsigned long * out_character_key, e_character_data_index * out_character_data_index, s_font_character const ** out_character);

private:
    c_font_cache_scope_lock m_lock;
};

class c_null_font_cache : public c_font_cache_base
{
public:
    c_null_font_cache(void);
    ~c_null_font_cache(void);

    virtual long character_data_get_hardware_block_index(e_character_data_index character_data_index);
    virtual void character_data_set_hardware_block_index(e_character_data_index character_data_index, long index);
    virtual void character_data_hardware_block_touched(e_character_data_index character_data_index);
    virtual bool get_pixels(unsigned long character_key, e_character_data_index character_data_index, s_font_character const * character, s_static_array<unsigned short, 16384> * pixel_buffer);
    virtual bool character_predict(e_font_id font_id, e_utf32 character);
    virtual bool character_load(e_font_id font, e_utf32 character, bool blocking, unsigned long * out_character_key, e_character_data_index * out_character_data_index, s_font_character const ** out_character);
};

/* ---------- prototypes */

extern void font_cache_new(void);
extern void font_cache_delete(void);
extern void font_cache_idle(void);
extern void font_cache_flush(void);
extern bool font_cache_locked(void);
extern void font_cache_list_print_string(void * context, char * string, long string_length, long block_index);
extern s_character_datum * character_get(e_character_data_index character_index);
extern void font_cache_debug_render(void);
extern void font_cache_precache(void);
extern void font_cache_get_physical_address_range(void const ** out_lower_bound, void const ** out_upper_bound);
extern void font_cache_get_virtual_address_range(void const ** out_lower_bound, void const ** out_upper_bound);
extern void font_cache_bitmap_save_to_targa(char const * filename);

/* ---------- globals */

extern bool g_font_cache_status;
extern bool g_font_cache_debug_texture;
extern bool g_font_cache_debug_graph;
extern bool g_font_cache_debug_list;

/* ---------- public code */

#endif // __FONT_CACHE_H__
