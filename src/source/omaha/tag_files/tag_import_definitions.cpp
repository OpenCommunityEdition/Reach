#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_import_definitions.cpp"

/* ---------- headers */

#include <xtl.h>
#include <string.h>
#include <time.h>

#include "omaha\tag_files\tag_import_definitions.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\config\version.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "foundation\baselib\system\system_identity_xenon.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\crc.h"
#include "omaha\multithreading\threads.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_group_streams.h"
#include "omaha\zlib\zlib.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * const event_level_names[k_event_level_count] =
{
    "verbose",
    "status",
    "message",
    "warning",
    "error",
    "critical",
};

static s_string_list_definition event_level_enum_definition =
{
    "event_level_enum_definition",
    k_event_level_count,
    event_level_names,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    60,
};

static s_tag_data_definition tag_import_file_zipped_data_definition =
{
    "tag_import_file_zipped_data_definition",
    9,
    0,
    MAXIMUM_TAG_IMPORT_FILE_ZIPPED_DATA_SIZE_IN_BYTES,
    "MAXIMUM_TAG_IMPORT_FILE_ZIPPED_DATA_SIZE_IN_BYTES",
};

static s_tag_data_definition event_text_data_definition =
{
    "event_text_data_definition",
    2,
    0,
    128 * 1024 * 1024,
    "128*k_meg",
};

static s_tag_struct_legacy_vtable tag_import_file_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition tag_import_file_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim tag_import_file_block_struct_definition_vtable_shim(&tag_import_file_block_struct_definition_legacy_vtable, &tag_import_file_block_struct_definition_manual_fixup);

static s_tag_field tag_import_file_block_fields[] =
{
    { _field_long_string, "path*" },
    { _field_string, "modification date*" },
    { _field_skip, "FHHQVW", reinterpret_cast<void const *>(sizeof(s_file_last_modification_date)) },
    { _field_long_integer, "checksum*:crc32" },
    { _field_long_integer, "size*:bytes" },
    { _field_data, "zipped data*", &tag_import_file_zipped_data_definition },
    { _field_long_block_index, "parent file", &tag_import_file_block },
    { _field_terminator },
};

static s_tag_struct_definition tag_import_file_block_struct_definition =
{
    "import file",
    "tag_import_file_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    40,
    { 0x18BC7ABD, 0x1D714018, 0xA85B2367, 0x8EA4FEC8 },
    tag_import_file_block_fields,
    sizeof(s_tag_import_file),
    "sizeof(s_tag_import_file)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &tag_import_file_block_struct_definition_vtable_shim,
};

s_tag_block_definition tag_import_file_block =
{
    "import file",
    "tag_import_file_block",
    MAXIMUM_FILES_PER_TAG_IMPORT_INFO,
    "MAXIMUM_FILES_PER_TAG_IMPORT_INFO",
    &tag_import_file_block_struct_definition,
};

static s_tag_struct_legacy_vtable tag_import_event_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition tag_import_event_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim tag_import_event_block_struct_definition_vtable_shim(&tag_import_event_block_struct_definition_legacy_vtable, &tag_import_event_block_struct_definition_manual_fixup);

static s_tag_field tag_import_event_block_fields[] =
{
    { _field_long_enum, "level*", &event_level_enum_definition },
    { _field_data, "event text*", &event_text_data_definition },
    { _field_terminator },
};

static s_tag_struct_definition tag_import_event_block_struct_definition =
{
    "tag_import_event_block",
    "tag_import_event_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    72,
    { 0x5FD317C5, 0x2AE94D0A, 0x94852357, 0x7E1ED251 },
    tag_import_event_block_fields,
    sizeof(s_tag_import_event),
    "sizeof(s_tag_import_event)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &tag_import_event_block_struct_definition_vtable_shim,
};

static s_tag_block_definition tag_import_event_block =
{
    "tag_import_event_block",
    "tag_import_event_block",
    UNSIGNED_SHORT_MAX,
    "UNSIGNED_SHORT_MAX",
    &tag_import_event_block_struct_definition,
};

static s_tag_struct_legacy_vtable not_global_tag_import_info_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition not_global_tag_import_info_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim not_global_tag_import_info_block_struct_definition_vtable_shim(&not_global_tag_import_info_block_struct_definition_legacy_vtable, &not_global_tag_import_info_block_struct_definition_manual_fixup);

static s_tag_field not_global_tag_import_info_block_fields[] =
{
    { _field_long_integer, "build*" },
    { _field_long_string, "version*" },
    { _field_string, "import date*" },
    { _field_string, "culprit*" },
    { _field_long_integer, "build number version*" },
    { _field_long_integer, "importer version*" },
    { _field_long_integer, "source content checksum 0*" },
    { _field_long_integer, "source content checksum 1*" },
    { _field_string, "import time*" },
    { _field_pad, "UZLKDVVKS", reinterpret_cast<void const *>(sizeof(long)) },
    { _field_block, "files*", &tag_import_file_block },
    { _field_block, "events*", &tag_import_event_block },
    { _field_terminator },
};

static s_tag_struct_definition not_global_tag_import_info_block_struct_definition =
{
    "not_global_tag_import_info_block",
    "not_global_tag_import_info_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    81,
    { 0xD28996E3, 0x274F4F26, 0xBEA82ACA, 0xA680F6CB },
    not_global_tag_import_info_block_fields,
    sizeof(s_tag_import_information),
    "sizeof(s_tag_import_information)",
    0,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &not_global_tag_import_info_block_struct_definition_vtable_shim,
};

static s_tag_block_definition not_global_tag_import_info_block =
{
    "not_global_tag_import_info_block",
    "not_global_tag_import_info_block",
    1,
    "1",
    &not_global_tag_import_info_block_struct_definition,
};

s_tag_stream_definition tag_import_information_stream_definition =
{
    "tag_import_information",
    2,
    k_tag_import_information_stream_tag,
    NULL,
    &not_global_tag_import_info_block,
};

/* ---------- public code */

bool tag_import_check_previous_version(s_tag_block const * import_info_block)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(120, import_info_block);

    if (import_info_block->count > 0)
    {
        long build_number = version_get_build_number();
        long build_number_sequence_identifier = version_get_build_number_sequence_identifier();
        s_tag_import_information const * information = static_cast<s_tag_import_information const *>(tag_block_get_element_with_size(import_info_block, 0, sizeof(s_tag_import_information)));

        if (information->build_number != NONE && build_number != NONE)
        {
            if (information->build_number_sequence_identifier > build_number_sequence_identifier)
            {
                generate_event(_event_error, "importing with MUCH older tool version, was %d.%d, this is %d.%d",
                    information->build_number_sequence_identifier,
                    information->build_number,
                    build_number_sequence_identifier,
                    build_number);
                success = false;
            }
            else if (information->build_number_sequence_identifier == build_number_sequence_identifier && build_number < information->build_number)
            {
                generate_event(_event_error, "importing with older tool version %d (was %d)", build_number, information->build_number);
                success = false;
            }
        }
    }

    return success;
}

bool tag_import_begin(s_tag_block * import_info_block)
{
    bool success = true;
    long build_number = version_get_build_number();
    long build_number_sequence_identifier = version_get_build_number_sequence_identifier();

    assert_tag_debug_untracked_jul_11_2011(166, import_info_block);

    if (tag_block_resize(import_info_block, 1))
    {
        s_tag_import_information * import_info = static_cast<s_tag_import_information *>(tag_block_get_element_with_size(import_info_block, 0, sizeof(s_tag_import_information)));
        char const * time_text = NULL;
        time_t current_time;

        tag_block_resize(&import_info->files, 0);

        if (time(&current_time))
        {
            time_text = ctime(&current_time);
        }

        if (time_text)
        {
            char * newline = NULL;

            csstrnzcpy(import_info->import_date, time_text, sizeof(import_info->import_date));
            newline = strchr(import_info->import_date, '\n');
            if (newline)
            {
                *newline = '\0';
            }
        }
        else
        {
            generate_event(_event_error, "failed to add import info - time/ctime() failed (the year is before 1970?)");
            success = false;
        }

        import_info->build_number = build_number;
        import_info->build_number_sequence_identifier = build_number_sequence_identifier;
        csstrnzcpy(import_info->version, version_get_full_string(), sizeof(import_info->version));
        system_get_user_name(import_info->culprit, sizeof(import_info->culprit));
        import_info->import_start_milliseconds = system_milliseconds();
    }
    else
    {
        generate_event(_event_error, "failed to add import info - tag_block_resize() failed");
        success = false;
    }

    return success;
}

bool tag_import_add_file(s_tag_block * import_info_block, s_file_reference * file)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(225, import_info_block);
    assert_tag_debug_untracked_jul_11_2011(226, file);

    if (file_exists(file))
    {
        s_tag_import_information * import_info = static_cast<s_tag_import_information *>(tag_block_get_element_with_size(import_info_block, 0, sizeof(s_tag_import_information)));
        long import_file_index = tag_block_add_element(&import_info->files);

        if (import_file_index != NONE)
        {
            unsigned long file_size = 0;
            void * buffer = file_read_into_memory(file, &file_size);

            if (buffer)
            {
                s_tag_import_file * import_file = static_cast<s_tag_import_file *>(tag_block_get_element_with_size(&import_info->files, import_file_index, sizeof(s_tag_import_file)));

                if (tag_data_resize(&import_file->zipped_data, file_size))
                {
                    unsigned long compressed_size = file_size;
                    int result = z_compress2(static_cast<Bytef *>(import_file->zipped_data.address), &compressed_size, static_cast<Bytef const *>(buffer), file_size, Z_BEST_COMPRESSION);

                    if (result == Z_OK)
                    {
                        if (tag_data_resize(&import_file->zipped_data, compressed_size))
                        {
                            s_file_last_modification_date last_modification_date;
                            SYSTEMTIME local_system_time;

                            if (file_get_last_modification_date(file, &last_modification_date) &&
                                FileTimeToSystemTime(reinterpret_cast<FILETIME const *>(&last_modification_date), &local_system_time))
                            {
                                static char const * const day_names[] =
                                {
                                    "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat",
                                };
                                static char const * const month_names[] =
                                {
                                    "", "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec",
                                };
                                char path[256];

                                file_reference_get_path(file, path);
                                csstrnzcpy(import_file->path, path, sizeof(import_file->path));
                                import_file->size = file_size;
                                import_file->checksum = crc_new();
                                import_file->checksum = crc_checksum_buffer(import_file->checksum, buffer, file_size);
                                import_file->last_modification_date = last_modification_date;
                                csnzprintf(import_file->modification_date, sizeof(import_file->modification_date), "%s %s %02d %04d %02d:%02d:%02d",
                                    day_names[local_system_time.wDayOfWeek],
                                    month_names[local_system_time.wMonth],
                                    local_system_time.wDay,
                                    local_system_time.wYear,
                                    local_system_time.wHour,
                                    local_system_time.wMinute,
                                    local_system_time.wSecond);
                            }
                            else
                            {
                                generate_event(_event_error, "failed to add import info - file_get_last_modification_date() failed");
                                success = false;
                            }
                        }
                        else
                        {
                            generate_event(_event_error, "failed to add import info - tag_data_resize() failed");
                            success = false;
                        }
                    }
                    else
                    {
                        generate_event(_event_error, "failed to add import info - compress2() failed");
                        success = false;
                    }
                }
                else
                {
                    generate_event(_event_error, "failed to add import info - tag_data_resize() failed");
                    success = false;
                }

                debug_free(buffer, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 309);
            }
            else
            {
                generate_event(_event_error, "failed to add import info - file_read_into_memory() failed");
                success = false;
            }
        }
        else
        {
            generate_event(_event_error, "failed to add import info - tag_block_add_element() failed");
            success = false;
        }
    }
    else
    {
        generate_event(_event_error, "failed to add import info - file_reference_create_from_path() failed (maybe file doesn't exist?)");
        success = false;
    }

    return success;
}

void tag_import_end(s_tag_block * import_info_block, long * out_checksum)
{
    s_tag_import_information * import_info = static_cast<s_tag_import_information *>(tag_block_get_element_with_size(import_info_block, 0, sizeof(s_tag_import_information)));
    long milliseconds_elapsed = system_milliseconds() - import_info->import_start_milliseconds;
    long seconds = milliseconds_elapsed / 1000;
    long minutes = milliseconds_elapsed / (60 * 1000);
    long hours = milliseconds_elapsed / (60 * 60 * 1000);

    milliseconds_elapsed -= seconds * 1000;
    seconds -= minutes * 60;
    minutes -= hours * 60;

    if (hours > 0)
    {
        csnzprintf(import_info->import_time, sizeof(import_info->import_time), "%d hour%s %d min%s %d.%01d secs",
            hours,
            hours > 1 ? "s" : "",
            minutes,
            minutes > 1 ? "s" : "",
            seconds,
            (milliseconds_elapsed + 50) / 100);
    }
    else if (minutes > 0)
    {
        csnzprintf(import_info->import_time, sizeof(import_info->import_time), "%d min%s %d.%01d secs",
            minutes,
            minutes > 1 ? "s" : "",
            seconds,
            (milliseconds_elapsed + 50) / 100);
    }
    else
    {
        csnzprintf(import_info->import_time, sizeof(import_info->import_time), "%d.%01d secs",
            seconds,
            (milliseconds_elapsed + 50) / 100);
    }

    import_info->import_start_milliseconds = 0;

    if (out_checksum)
    {
        *out_checksum = tag_import_build_checksum(import_info);
    }
}

long tag_import_build_checksum(s_tag_import_information const * import_info_block)
{
    long checksum = 0;
    long character_index;
    long date_string_length;

    assert_tag_debug_untracked_jul_11_2011(394, import_info_block);

    date_string_length = strlen(import_info_block->import_date);
    for (character_index = 0; character_index < date_string_length; character_index += sizeof(long))
    {
        char characters[8];

        strncpy(characters, &import_info_block->import_date[character_index], sizeof(long));
        checksum ^= *reinterpret_cast<long const *>(characters);
    }

    byte_swap_memory(&checksum, 1, _4byte);

    return checksum;
}

bool tag_import_extract_to_file(s_tag_block const * import_info_block, long file_index, s_file_reference * file)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(420, import_info_block);
    assert_tag_debug_untracked_jul_11_2011(421, file);

    if (file_exists(file))
    {
        s_tag_import_information const * import_info = static_cast<s_tag_import_information const *>(tag_block_get_element_with_size(import_info_block, 0, sizeof(s_tag_import_information)));
        s_tag_import_file const * import_file = static_cast<s_tag_import_file const *>(tag_block_get_element_with_size(&import_info->files, file_index, sizeof(s_tag_import_file)));
        unsigned long file_size = import_file->size;
        void * buffer = debug_malloc(import_file->size, _debug_memory_none, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 428, NONE, NULL, NULL, NULL);
        int result;

        assert_tag_debug_untracked_jul_11_2011(431, buffer);

        result = z_uncompress(static_cast<Bytef *>(buffer), &file_size, static_cast<Bytef const *>(import_file->zipped_data.address), import_file->zipped_data.size);
        assert_tag_debug_untracked_jul_11_2011(439, result==Z_OK);

        success = file_write(file, file_size, buffer);
        assert_tag_debug_untracked_jul_11_2011(443, success);

        debug_free(buffer, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 445);
    }
    else
    {
        success = false;
    }

    return success;
}

c_tag_import_event_logger::c_tag_import_event_logger(long tag_index, char const * category_name, e_event_level minimum_level) :
    c_event_listener(""),
    m_tag_index(tag_index),
    m_event_count(0),
    m_minimum_level(minimum_level)
{
    s_tag_block * import_info_block = tag_get_or_create_import_information(m_tag_index);

    if (import_info_block)
    {
        s_tag_import_information * import_info = static_cast<s_tag_import_information *>(tag_block_get_element_with_size(import_info_block, 0, sizeof(s_tag_import_information)));

        tag_block_resize(&import_info->events, k_tag_import_event_block_growth);
    }

    register_listener();
}

c_tag_import_event_logger::~c_tag_import_event_logger(void)
{
    s_tag_block * import_info_block;

    unregister_listener();

    import_info_block = tag_try_and_get_import_information(m_tag_index);
    if (import_info_block && import_info_block->count > 0)
    {
        s_tag_import_information * import_info = static_cast<s_tag_import_information *>(tag_block_get_element_with_size(import_info_block, 0, sizeof(s_tag_import_information)));

        tag_block_resize(&import_info->events, m_event_count);
    }
}

void c_tag_import_event_logger::handle_event(e_event_level level, char const * event_text)
{
    if (is_main_thread() && level >= m_minimum_level)
    {
        s_tag_block * import_info_block = tag_try_and_get_import_information(m_tag_index);

        if (import_info_block && import_info_block->count > 0)
        {
            s_tag_import_information * import_info = static_cast<s_tag_import_information *>(tag_block_get_element_with_size(import_info_block, 0, sizeof(s_tag_import_information)));
            unsigned long new_event_count = import_info->events.count;

            if (new_event_count <= static_cast<unsigned long>(m_event_count))
            {
                new_event_count += k_tag_import_event_block_growth;
            }

            new_event_count = new_event_count > static_cast<unsigned long>(tag_import_event_block.maximum_element_count) ? tag_import_event_block.maximum_element_count : new_event_count;

            if (new_event_count > static_cast<unsigned long>(import_info->events.count))
            {
                tag_block_resize(&import_info->events, new_event_count);
            }

            if (static_cast<unsigned long>(m_event_count) < static_cast<unsigned long>(import_info->events.count))
            {
                long event_index = m_event_count;
                long event_text_length = strlen(event_text);
                s_tag_import_event * import_event;

                m_event_count++;

                import_event = static_cast<s_tag_import_event *>(tag_block_get_element_with_size(&import_info->events, event_index, sizeof(s_tag_import_event)));
                import_event->level = level;
                if (tag_data_resize(&import_event->event_text, event_text_length + 1))
                {
                    csstrnzcpy(static_cast<char *>(tag_data_get_pointer(&import_event->event_text, 0, event_text_length + 1)), event_text, event_text_length + 1);
                }
            }
        }
    }
}

s_tag_block * tag_try_and_get_import_information(long tag_index)
{
    s_tag_block * import_info_block = tag_try_and_get_alternate_stream_block(tag_index, k_tag_import_information_stream_tag);

    return import_info_block;
}

s_tag_block * tag_get_or_create_import_information(long tag_index)
{
    s_tag_block * import_info_block = tag_get_alternate_stream_root_block(tag_index, k_tag_import_information_stream_tag);

    tag_block_resize(import_info_block, 1);

    return import_info_block;
}

void tag_clear_import_information(long tag_index)
{
    s_tag_block * import_info_block = tag_try_and_get_alternate_stream_block(tag_index, k_tag_import_information_stream_tag);

    if (import_info_block)
    {
        tag_block_delete_all_elements(import_info_block);
    }
}

/* ---------- private code */
