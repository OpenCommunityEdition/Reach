/* ---------- headers */

#include <stdio.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\hash.h"
#include "foundation\baselib\datatypes\hash_table.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\string_id_constants.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\string_ids.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void dump_strings_to_csv_file(char const * filename);
void dump_strings(void);
bool load_hash_tables(void);
void initialize_hash_tables(c_allocation_interface * allocation);
unsigned long long_hash_table_hash_function(void const * key);
bool long_hash_table_compare_function(void const * key1, void const * key2);
void reset_hash_tables(void);
long add_string_to_hashtables(char const * string, long constant_index, long storage_index);

/* ---------- globals */

long g_maximum_string_id_count;
s_string_id_globals g_string_id_globals;

/* ---------- public code */

void string_id_initialize(c_allocation_interface * allocation)
{
    g_string_id_globals.ascii_strings = static_cast<char const **>(debug_malloc(
        k_maximum_string_ids * sizeof(char const *),
        _debug_memory_none,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        121,
        -1,
        NULL,
        NULL,
        NULL));
    assert_tag_debug_untracked_jul_11_2011(122, g_string_id_globals.ascii_strings != NULL);

    g_string_id_globals.ascii_storage = static_cast<char *>(debug_malloc(
        k_maximum_string_id_storage_size,
        _debug_memory_none,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        124,
        -1,
        NULL,
        NULL,
        NULL));
    assert_tag_debug_untracked_jul_11_2011(125, g_string_id_globals.ascii_storage != NULL);

    initialize_hash_tables(allocation);
    reset_hash_tables();
    load_hash_tables();
}

void string_id_dispose(void)
{
    if (g_string_id_globals.ascii_strings != NULL)
    {
        debug_free(g_string_id_globals.ascii_strings, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 169);
        g_string_id_globals.ascii_strings = NULL;
        g_string_id_globals.ascii_string_count = 0;
    }

    if (g_string_id_globals.ascii_storage != NULL)
    {
        debug_free(g_string_id_globals.ascii_storage, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 176);
        g_string_id_globals.ascii_storage = NULL;
        g_string_id_globals.next_ascii_storage_index = 0;
    }

    if (g_string_id_globals.string_to_id_hash_table.is_created())
    {
        g_string_id_globals.string_to_id_hash_table.dispose(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 183);
    }

    if (g_string_id_globals.id_to_storage_index_hash_table.is_created())
    {
        g_string_id_globals.id_to_storage_index_hash_table.dispose(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 188);
    }
}

void string_id_reset(void)
{
    bool success = true;
    g_maximum_string_id_count = MAX(g_string_id_globals.ascii_string_count, g_maximum_string_id_count);

    memset(g_string_id_globals.ascii_strings, 0, k_maximum_string_ids * sizeof(char const *));
    g_string_id_globals.ascii_string_count = 0;

    memset(g_string_id_globals.ascii_storage, 0, k_maximum_string_id_storage_size);
    g_string_id_globals.next_ascii_storage_index = 0;

    if (success)
    {
        reset_hash_tables();
    }

    if (success)
    {
        success = load_hash_tables();
    }
}

char * string_id_get_string(long id, char * output_buffer, long buffer_length)
{
    assert_tag_debug_untracked_jul_11_2011(224, output_buffer != NULL);

    char * result = NULL;
    long storage_index = k_string_id_invalid;

    g_string_id_globals.id_to_storage_index_hash_table.find(reinterpret_cast<long const *>(id), &storage_index);
    output_buffer[0] = '\0';

    if (storage_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(235, storage_index >= 0 && storage_index < g_string_id_globals.next_ascii_storage_index);
        csstrnzcpy(output_buffer, g_string_id_globals.ascii_storage + storage_index, buffer_length);
        result = output_buffer;
    }

    return result;
}

char * string_id_get_string(long id, char (&buffer)[k_tag_string_id_length])
{
    return string_id_get_string(id, buffer, NUMBEROF(buffer));
}

char const * string_id_get_string_const(long id)
{
    char const * result = NULL;
    long storage_index = k_string_id_invalid;

    g_string_id_globals.id_to_storage_index_hash_table.find(reinterpret_cast<long const *>(id), &storage_index);

    if (storage_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(262, storage_index >= 0 && storage_index < g_string_id_globals.next_ascii_storage_index);
        result = g_string_id_globals.ascii_storage + storage_index;
    }

    return result;
}

char const * string_id_get(long id)
{
    return string_id_get_string_const(id);
}

long string_id_new(char const * string)
{
    c_static_string<k_tag_string_id_length> static_string(string);
    string_id_convert_static_string(&static_string);

    long result = string_id_retrieve(static_string.get_string());
    if (result == k_string_id_invalid)
    {
        result = string_id_add_to_string_id_table(static_string.get_string());
    }

    return result;
}

void dump_strings_to_csv_file(char const * filename)
{
    FILE * file = fopen(filename, "wb");
    if (file != NULL)
    {
        fprintf(file, "Index,Total,String\r\n");
        for (long index = 0; index < g_string_id_globals.ascii_string_count; index++)
        {
            char const * string = g_string_id_globals.ascii_strings[index];
            long total_bytes = static_cast<long>((string - g_string_id_globals.ascii_storage) + strlen(string) + 1);
            fprintf(file, "%d,%d,%s\r\n", index, total_bytes, string);
        }
        fclose(file);
    }
}

long string_id_add_to_string_id_table(char const * string)
{
    long result = k_string_id_invalid;
    long index = k_string_id_invalid;
    char const * filename = "string_id_dump.csv";

    if (g_string_id_globals.ascii_string_count >= k_maximum_string_ids)
    {
        c_debug_output_path path;
        dump_strings_to_csv_file(path.get_path(filename));
        dump_strings();
        halt_tag_debug_untracked_jul_11_2011(338, "maximum string ids exceeded");
        goto done;
    }

    assert_tag_debug_untracked_jul_11_2011(342, 0 == strlen(""));

    if (g_string_id_globals.next_ascii_storage_index + strlen(string) + 1 > k_maximum_string_id_storage_size)
    {
        c_debug_output_path path;
        dump_strings_to_csv_file(path.get_path(filename));
        dump_strings();
        halt_tag_debug_untracked_jul_11_2011(349, "maximum string storage exceeded");
        goto done;
    }

    index = g_string_id_globals.ascii_string_count;
    g_string_id_globals.ascii_strings[g_string_id_globals.ascii_string_count] = g_string_id_globals.ascii_storage + g_string_id_globals.next_ascii_storage_index;
    g_string_id_globals.ascii_string_count++;

    {
        long string_length = static_cast<long>(strlen(string));
        char const * stored_string = g_string_id_globals.ascii_storage + g_string_id_globals.next_ascii_storage_index;
        long copy_length = (string_length + 1 > k_maximum_string_id_storage_size - g_string_id_globals.next_ascii_storage_index)
            ? (k_maximum_string_id_storage_size - g_string_id_globals.next_ascii_storage_index)
            : (string_length + 1);
        csstrnzcpy(g_string_id_globals.ascii_storage + g_string_id_globals.next_ascii_storage_index, string, copy_length);

        result = add_string_to_hashtables(stored_string, index, g_string_id_globals.next_ascii_storage_index);
        g_string_id_globals.next_ascii_storage_index += string_length + 1;
    }

done:
    return result;
}

void dump_strings(void)
{
    generate_event(_event_warning, "dumping %d strings", g_string_id_globals.ascii_string_count);
    for (long index = 0; index < g_string_id_globals.ascii_string_count; index++)
    {
        generate_event(_event_warning, "string #%d '%s'", index, g_string_id_globals.ascii_strings[index]);
    }
}

bool string_id_is_string(long id, char const * string)
{
    bool is_equal = false;
    if (id != k_string_id_invalid)
    {
        long found_id = string_id_retrieve(string);
        is_equal = (id == found_id);
    }
    return is_equal;
}

unsigned int string_id_length(long id)
{
    return strlen(string_id_get_string_const(id));
}

void c_old_string_id::set_string(char const * string)
{
    m_id = string_id_new(string);
}

bool load_hash_tables(void)
{
    bool success = true;
    for (long constant_index = 0; constant_index < NUMBEROF(g_constant_string_id_table); constant_index++)
    {
        c_static_string<k_tag_string_id_length> converted_string(g_constant_string_id_table[constant_index].string);
        string_id_convert_static_string(&converted_string);
        long id = string_id_add_to_string_id_table(converted_string.get_string());
        assert_tag_debug_untracked_jul_11_2011(418, id == g_constant_string_id_table[constant_index].id);
    }
    return success;
}

bool c_old_string_id::is_string(char const * string) const
{
    return m_id != k_string_id_invalid && m_id == string_id_retrieve(string);
}

char const * c_old_string_id::get_string(void) const
{
    return string_id_get_string_const(m_id);
}

long string_id_retrieve(char const * string)
{
    long result = k_string_id_invalid;
    c_static_string<k_tag_string_id_length> converted_string(string);
    string_id_convert_static_string(&converted_string);

    char const * found = g_string_id_globals.string_to_id_hash_table.find(converted_string.get_string(), &result);
    if (found == NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(721, result == k_string_id_invalid);
    }

    return result;
}

void string_id_convert_string(char * string, unsigned int length)
{
    ascii_strnlwr(string, length);
    string_replace_character(string, ' ', '_');
    string_replace_character(string, '-', '_');
}

void string_id_convert_static_string(c_static_string<k_tag_string_id_length> * string)
{
    ascii_strnlwr(string->get_buffer(), k_tag_string_id_length);
    string_replace_character(string->get_buffer(), ' ', '_');
    string_replace_character(string->get_buffer(), '-', '_');
}

void initialize_hash_tables(c_allocation_interface * allocation)
{
    g_string_id_globals.string_to_id_hash_table.create(
        "string id globals",
        k_string_id_hash_table_bucket_count,
        k_maximum_string_ids,
        string_hash_table_hash_function,
        string_hash_table_compare_function,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        785,
        allocation);

    g_string_id_globals.id_to_storage_index_hash_table.create(
        "string id mapping globals",
        k_string_id_hash_table_bucket_count,
        k_maximum_string_ids,
        long_hash_table_hash_function,
        long_hash_table_compare_function,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        794,
        allocation);
}

unsigned long long_hash_table_hash_function(void const * key)
{
    c_hash hash;
    unsigned long result = 0;
    long value = reinterpret_cast<long>(key);
    unsigned char const * bytes = reinterpret_cast<unsigned char const *>(&value);
    for (unsigned int index = 0; index < sizeof(long); index++)
    {
        hash.add_byte(bytes[index]);
    }
    result = hash.get_hash();
    return result;
}

bool long_hash_table_compare_function(void const * key1, void const * key2)
{
    return key1 == key2;
}

void reset_hash_tables(void)
{
    g_string_id_globals.string_to_id_hash_table.reset();
    g_string_id_globals.id_to_storage_index_hash_table.reset();
    g_string_id_globals.next_global_string_id = k_first_dynamic_string_id;
}

long add_string_to_hashtables(char const * string, long constant_index, long storage_index)
{
    long new_id = k_string_id_invalid;
    bool success = false;

    if (VALID_INDEX(constant_index, NUMBEROF(g_constant_string_id_table)))
    {
        new_id = g_constant_string_id_table[constant_index].id;
    }
    else
    {
        if ((g_string_id_globals.next_global_string_id & k_string_id_namespace_mask) == k_string_id_namespace_mask)
        {
            char const * filename = "string_id_dump.csv";
            c_debug_output_path path;
            dump_strings_to_csv_file(path.get_path(filename));
            dump_strings();
            halt_tag_debug_untracked_jul_11_2011(837, "globals string id namespace is full");
            goto done;
        }
        new_id = g_string_id_globals.next_global_string_id;
        g_string_id_globals.next_global_string_id++;
    }

    success = g_string_id_globals.string_to_id_hash_table.add(string, &new_id);
    assert_tag_debug_untracked_jul_11_2011(847, success);

    success = g_string_id_globals.id_to_storage_index_hash_table.add(reinterpret_cast<long const *>(new_id), &storage_index);
    assert_tag_debug_untracked_jul_11_2011(851, success);

done:
    return new_id;
}

void string_id_print_name(long id)
{
    char text[k_tag_string_id_length];
    string_id_get_string(id, text);
    output_message(text);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
