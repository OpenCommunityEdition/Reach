#pragma once
#ifndef __GAME_STATE_XENON_H__
#define __GAME_STATE_XENON_H__

/* ---------- headers */

#include "omaha\cache\optional_cache.h"

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

enum
{
    k_saved_game_storage_max_count = 2,
    k_game_state_xenon_film_reference_storage_file_count = 22,
    k_game_state_xenon_storage_file_count = 24,
    k_game_state_file_size = 0x00A70000,
    k_game_state_storage_file_identifier_magic = 0xBEEF,
    k_game_state_async_category_signature = 6,
    k_game_state_async_category_sync_write = 7,
    k_game_state_async_category_io = 9,
    k_game_state_async_priority = 4,
};

enum e_game_state_storage_type
{
    _game_state_storage_none = 0,
    _game_state_storage_memory = 1,
    _game_state_storage_file = 2,
    k_game_state_storage_type_count = 3,
};

enum e_game_state_storage_file_flags
{
    _game_state_storage_file_valid_for_read_bit = 0,
    k_game_state_storage_file_flags_count = 1,
};

enum e_game_state_buffer_life_cycle
{
    _game_state_buffer_life_cycle_idle = 0,
    _game_state_buffer_life_cycle_allocated = 1,
    _game_state_buffer_life_cycle_ready_to_sign = 2,
    _game_state_buffer_life_cycle_signing = 3,
    _game_state_buffer_life_cycle_writing = 4,
};

/* ---------- definitions */

struct s_game_state_signature_task
{
    long unused;
};

struct s_game_state_file_storage_manfiest
{
    void initialize(void);

    s_static_array<long, k_saved_game_storage_max_count> file_identifiers;
};

struct s_game_state_storage_file
{
    c_flags<e_game_state_storage_file_flags, unsigned char, k_game_state_storage_file_flags_count> flags;
    c_flags<long, unsigned char, k_saved_game_storage_max_count> game_reference_flags;
    c_flags<long, unsigned short, 11> saved_film_reference_flags;
    s_file_handle file_handle;
};

class c_game_state_xenon_storage_file_manager
{
public:
    enum e_reference_type
    {
        _reference_game = 0,
        _reference_film = 1,
        k_reference_type_count = 2,
    };

    void initialize(void);
    void dispose(void);
    void clear(void);
    long allocate_file_storage(long slot_index);
    void increment_refrence(e_reference_type reference_type, long reference_identifier, long identifier);
    void decrement_refrence(e_reference_type reference_type, long reference_identifier, long identifier);
    void set_valid_for_read(long identifier, bool valid_for_read);
    bool initialized(void) const;
    bool get_referenced(long identifier) const;
    bool get_referenced_by_type(e_reference_type reference_type, long identifier) const;
    bool get_valid_for_read(long identifier) const;
    s_file_handle get_file_handle(long identifier) const;
    s_file_handle get_file_handle_allow_unreferenced(long identifier) const;
    long get_referenced_count(void) const;
    long get_referenced_count_by_type(e_reference_type reference_type) const;
    void verify_identifier(long identifier) const;
    void validate(void) const;

private:
    bool initialize_storage_directory(void);
    bool initialize_storage_file(long file_index);
    void dispose_storage_file(long file_index);
    s_game_state_storage_file * get_storage_file_writable(long identifier);
    s_game_state_storage_file const * get_storage_file(long identifier) const;
    long get_file_index_from_identifier(long identifier) const;
    long get_identifier_from_file_index(long file_index) const;

    s_static_array<s_game_state_storage_file, k_game_state_xenon_storage_file_count> m_files;
    bool m_initialized;
};

struct s_xenon_game_state_globals
{
    bool allocated;
    void * allocation;
    long allocation_size;
    void * buffer;
    long buffer_size;
    long buffer_size_to_persist;
    e_game_state_storage_type storage_type;
    void * game_state_storage_buffer;
    long game_state_storage_buffer_size;
    bool game_state_storage_buffer_valid;
    long working_file_identifier;
    s_game_state_file_storage_manfiest runtime_manifest;
    c_game_state_xenon_storage_file_manager file_manager;
    e_game_state_buffer_life_cycle async_buffer_life_cycle;
    void * async_buffer;
    s_async_task_id game_state_signing_task;
    c_async_completion_flag signing_complete;
    c_async_completion_flag writing_complete;
    c_synchronized_int32 bytes_written;
    void * temporary_buffer;
};

class c_game_state_xenon_optional_cache_saving_callback :
    public c_optional_cache_user_callback
{
public:
    virtual char const * get_name(void);
    virtual void get_memory_configuration(e_map_memory_configuration memory_configuration, s_optional_cache_user_memory_configuration * out_configuration);
    virtual void idle(void const * buffer);
    virtual void terminate(void const * buffer);
};

class c_game_state_xenon_optional_cache_loading_callback :
    public c_optional_cache_user_callback
{
public:
    virtual char const * get_name(void);
    virtual void get_memory_configuration(e_map_memory_configuration memory_configuration, s_optional_cache_user_memory_configuration * out_configuration);
    virtual void idle(void const * buffer);
    virtual void terminate(void const * buffer);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_STATE_XENON_H__

