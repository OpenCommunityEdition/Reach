/* ---------- headers */

#include <string.h>

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\cseries\async_spasm.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\language.h"
#include "omaha\editor\editor_stubs.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\game_preferences.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\shell\shell.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\text\draw_string.h"
#include "omaha\text\font_cache.h"
#include "omaha\text\font_fallback.h"
#include "omaha\text\font_group.h"
#include "omaha\text\font_loading.h"
#include "omaha\text\font_package_cache.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\text\\font_loading.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void fonts_copy_to_hard_drive(void);
static void get_dvd_font_directory(s_file_reference * file_reference);
static void get_hard_drive_font_directory(s_file_reference * file_reference);
static bool get_dvd_font_modification_date(s_file_last_modification_date * modification_date);
static void fonts_invalidate_cached_fonts(void);
static void fonts_select_language(void);
static void get_font_master_filename(e_language language, char * buffer, long length);
static bool fonts_begin_loading(bool block);
static void fonts_close(void);
static void font_loading_idle(void);
static void font_load(s_font_loading_state * loading_state, e_font_index font_index, char const * filename, bool blocking);
static void get_active_font_directory(s_file_reference * file_reference);
static void font_block_until_load_completes(s_font_loading_state * loading_state);
static void font_load_idle(s_font_loading_state * loading_state, bool * out_failure_reported);
static void font_close_loaded_file(s_font_loading_state * loading_state);
static e_async_completion font_load_callback(void * context);

/* ---------- globals */

char const * const k_hard_drive_font_directory = "cache0:\\maps\\cached_fonts\\";
char const * const k_dvd_font_directory = "d:\\maps\\fonts\\";
char const * const k_font_package_base_name = "font_package";
char const * const k_font_package_suffix = ".bin";

/* ---------- private variables */

static s_font_globals g_font_globals;

/* ---------- public code */

void font_initialize_emergency(void)
{
    if (!g_font_globals.initialized)
    {
        memset(&g_font_globals, 0, sizeof(g_font_globals));
        g_font_globals.language = _language_invalid;
        fallback_font_initialize();
        font_cache_new();
        font_package_cache_new();
        g_font_globals.initialized = true;
    }
    {
        c_font_cache_mt_safe font_cache;
        g_font_globals.emergency_mode = true;
    }
}

void font_initialize(void)
{
    if (!g_managed_dll || game_in_editor())
    {
        assert_tag_debug_untracked_jul_11_2011(205, !g_font_globals.initialized);
        memset(&g_font_globals, 0, sizeof(g_font_globals));
        g_font_globals.language = _language_invalid;
        fallback_font_initialize();
        fonts_select_language();
        fonts_copy_to_hard_drive();
        fonts_begin_loading(false);
        font_package_cache_new();
        font_cache_new();
        g_font_globals.initialized = true;
    }
}

void font_dispose(void)
{
    if (g_font_globals.initialized)
    {
        fonts_close();
        font_cache_delete();
        font_package_cache_delete();
    }
    memset(&g_font_globals, 0, sizeof(g_font_globals));
}

void font_idle(void)
{
    if (g_font_globals.initialized && !font_in_emergency_mode())
    {
        font_loading_idle();
        font_cache_idle();
        font_package_cache_idle();
    }
}

void font_reload(void)
{
    c_font_cache_mt_safe font_cache;
    fonts_invalidate_cached_fonts();
    font_cache_flush();
    font_package_cache_flush();
    fonts_close();
    fonts_select_language();
    fonts_copy_to_hard_drive();
    fonts_begin_loading(true);
}

bool font_in_emergency_mode(void)
{
    return g_font_globals.emergency_mode;
}

s_font_header const * font_get_header_internal(e_font_index font_index)
{
    s_font_header const * header = 0;
    if (g_font_globals.package_file_header != 0
        && font_index >= 0
        && font_index < g_font_globals.package_file_header->font_count)
    {
        long header_offset = g_font_globals.package_file_header->fonts[font_index].header_offset;
        header = static_cast<s_font_header const *>(offset_pointer(g_font_globals.package_file_header, header_offset));
    }
    if (header == 0 && font_index == _font_index_fallback)
    {
        header = fallback_font_get_header();
    }
    return header;
}

char const * font_get_debug_name(e_font_index font_index)
{
    s_font_header const * header = font_get_header_internal(font_index);
    char const * name = 0;
    if (header != 0)
    {
        name = header->debug_name;
    }
    else if (font_index == _font_index_fallback)
    {
        name = "fallback-font";
    }
    return name;
}

s_font_header const * font_get_header(e_font_id font_id)
{
    e_font_index font_index = font_get_font_index(font_id);
    return font_get_header_internal(font_index);
}

e_font_index font_get_font_index(e_font_id font_id)
{
    e_font_index font_index = _font_index_none;
    if (g_font_globals.package_file_header != 0
        && font_id >= 0
        && static_cast<unsigned long>(font_id) < k_font_package_maximum_fonts)
    {
        font_index = static_cast<e_font_index>(g_font_globals.package_file_header->font_mapping[font_id]);
    }
    if (font_in_emergency_mode() || font_index == _font_index_none)
    {
        font_index = _font_index_fallback;
    }
    return font_index;
}

s_font_package_file_header const * font_get_package_header_internal(void)
{
    return g_font_globals.package_file_header;
}

bool font_get_package_file_handle(s_file_handle * out_handle)
{
    bool success = false;
    if (g_font_globals.package_loading_state.file_open)
    {
        success = file_reference_get_file_handle(&g_font_globals.package_loading_state.file_reference, out_handle);
    }
    return success;
}

long font_table_get_font_file_references(
    char const * text,
    s_file_reference const * directory,
    s_file_reference * references,
    long max_references,
    long * font_id_mapping,
    long max_font_ids)
{
    char * file_name;
    char font_table_copy[k_maximum_font_table_size];
    csstrtok_data data;
    long count = 0;
    long const k_absolute_max_references = 11;
    char const * file_names[11];
    long font_id;

    assert_tag_debug_untracked_jul_11_2011(443, text);
    assert_tag_debug_untracked_jul_11_2011(444, directory);
    assert_tag_debug_untracked_jul_11_2011(445, references || max_references==0);
    assert_tag_debug_untracked_jul_11_2011(446, font_id_mapping || max_font_ids==0);
    assert_tag_debug_untracked_jul_11_2011(448, strlen(text)<k_maximum_font_table_size);

    csstrnzcpy(font_table_copy, text, NUMBEROF(font_table_copy));
    memset(font_id_mapping, NONE, sizeof(long) * max_font_ids);

    for (file_name = csstrtok(font_table_copy, "\t\n\r ", _cstrtok_delimiter_mode_skip, &data), font_id = 0;
        file_name != 0;
        file_name = csstrtok(0, "\t\n\r ", _cstrtok_delimiter_mode_skip, &data), font_id++)
    {
        long duplicate_index = NONE;

        long font_index;
        for (font_index = 0; font_index < (count > k_absolute_max_references ? k_absolute_max_references : count); font_index++)
        {
            csstrnlwr(file_name, 256);
            if (strcmp(file_names[font_index], file_name) == 0)
            {
                assert_tag_debug_untracked_jul_11_2011(463, duplicate_index==NONE);
                duplicate_index = font_index;
            }
        }

        if (duplicate_index != NONE)
        {
            if (font_id < max_font_ids)
            {
                font_id_mapping[font_id] = duplicate_index;
            }
        }
        else if (count < k_absolute_max_references)
        {
            file_names[count] = file_name;
            if (count < max_references)
            {
                file_reference_copy(&references[count], directory);
                file_reference_set_name(&references[count], file_name);
            }
            else
            {
                generate_event(_event_error, "fonts: font table is too long, discarding '%s' (#%d>#%d)", file_name, count, max_references);
            }
            if (font_id < max_font_ids)
            {
                font_id_mapping[font_id] = count;
            }
            count++;
        }

    }
    return count;
}

/* ---------- private code */

static void fonts_copy_to_hard_drive(void)
{
    g_font_globals.cached_to_hard_drive = false;
    if (shell_has_utility_drive())
    {
        s_file_last_modification_date dvd_font_date;
        s_file_last_modification_date fonts_last_modification_date;
        s_file_reference hdd_font_directory;
        s_file_reference dvd_font_directory;
        e_language last_font_language;
        bool copy_fonts = false;

        get_dvd_font_directory(&dvd_font_directory);
        get_hard_drive_font_directory(&hdd_font_directory);
        global_preferences_get_last_fonts_modification_date(&fonts_last_modification_date);
        last_font_language = global_preferences_get_last_font_language();

        copy_fonts |= !file_exists(&hdd_font_directory);
        copy_fonts |= !get_dvd_font_modification_date(&dvd_font_date);
        copy_fonts |= file_compare_last_modification_dates(&fonts_last_modification_date, &dvd_font_date) != 0;
        copy_fonts |= last_font_language != g_font_globals.language;

        if (copy_fonts)
        {
            bool copy_succeeded = true;
            fonts_invalidate_cached_fonts();
            global_preferences_flush();
            copy_succeeded = file_create_parent_directories_if_not_present(&hdd_font_directory);
            if (copy_succeeded)
            {
                if (file_exists(&hdd_font_directory))
                {
                    s_file_reference existing_file;
                    for (long found_count = find_files(0, &hdd_font_directory, 1, &existing_file);
                        found_count == 1;
                        found_count = find_files(0, &hdd_font_directory, 1, &existing_file))
                    {
                        file_delete(&existing_file);
                    }
                }
                else
                {
                    copy_succeeded = file_create(&hdd_font_directory);
                    if (!copy_succeeded)
                    {
                        generate_event(_event_critical, "fonts: failed to create hard drive font directory!");
                    }
                }
            }
            else
            {
                generate_event(_event_critical, "fonts: failed to create hard drive font parent directories!");
            }

            if (copy_succeeded)
            {
                s_file_reference source_file;
                s_file_reference destination_file;
                char font_master_filename[256];

                get_font_master_filename(g_font_globals.language, font_master_filename, NUMBEROF(font_master_filename));
                file_reference_copy(&source_file, &dvd_font_directory);
                file_reference_set_name(&source_file, font_master_filename);
                file_reference_copy(&destination_file, &hdd_font_directory);
                file_reference_set_name(&destination_file, font_master_filename);
                copy_succeeded = file_copy_to(&source_file, &destination_file, true);
                if (copy_succeeded)
                {
                }
                else
                {
                    generate_event(_event_critical, "fonts: failed to copy font master file from dvd to hard drive!");
                }
            }

            if (copy_succeeded)
            {
                global_preferences_set_last_font_language(g_font_globals.language);
                global_preferences_set_last_fonts_modification_date(&dvd_font_date);
                g_font_globals.cached_to_hard_drive = true;
            }
            else
            {
                generate_event(_event_critical, "fonts: failed to copy fonts to hard drive even though it is present!");
            }
        }
        else
        {
            generate_event(_event_message, "fonts: don't need to copy fonts to hard drive, they should already be cached");
            g_font_globals.cached_to_hard_drive = true;
        }
    }
}

static void get_dvd_font_directory(s_file_reference * file_reference)
{
    file_reference_create_from_path(file_reference, k_dvd_font_directory, true);
}

static void get_hard_drive_font_directory(s_file_reference * file_reference)
{
    file_reference_create_from_path(file_reference, k_hard_drive_font_directory, true);
}

static bool get_dvd_font_modification_date(s_file_last_modification_date * modification_date)
{
    s_file_reference dvd_master_file_reference;
    s_file_reference dvd_font_directory;
    char font_master_filename[256];

    assert_tag_debug_untracked_jul_11_2011(546, modification_date);
    memset(modification_date, 0, sizeof(modification_date));
    get_dvd_font_directory(&dvd_font_directory);
    file_reference_copy(&dvd_master_file_reference, &dvd_font_directory);
    get_font_master_filename(g_font_globals.language, font_master_filename, NUMBEROF(font_master_filename));
    file_reference_set_name(&dvd_master_file_reference, font_master_filename);
    bool found = file_get_last_modification_date(&dvd_master_file_reference, modification_date);
    return found;
}

static void fonts_invalidate_cached_fonts(void)
{
    if (global_preferences_get_last_font_language() != _language_invalid)
    {
        global_preferences_set_last_font_language(_language_invalid);
        global_preferences_flush();
    }
}

static void fonts_select_language(void)
{
    e_language language = get_current_language();
    if (language != _language_english)
    {
        char font_master_filename[256];
        s_file_reference dvd_font_directory;
        s_file_reference dvd_master_file_reference;

        get_font_master_filename(language, font_master_filename, NUMBEROF(font_master_filename));
        get_dvd_font_directory(&dvd_font_directory);
        file_reference_copy(&dvd_master_file_reference, &dvd_font_directory);
        file_reference_set_name(&dvd_master_file_reference, font_master_filename);
        if (!file_exists(&dvd_master_file_reference))
        {
            language = _language_english;
        }
    }
    assert_tag_debug_untracked_jul_11_2011(897, language!=_language_invalid);
    g_font_globals.language = language;
}

static void get_font_master_filename(e_language language, char * buffer, long length)
{
    assert_tag_debug_untracked_jul_11_2011(912, language!=_language_invalid);
    assert_tag_debug_untracked_jul_11_2011(913, buffer);
    csstrnzcpy(buffer, k_font_package_base_name, length);
    if (language != _language_english)
    {
        char const * language_suffix = get_language_suffix(language, true);
        if (*language_suffix != 0)
        {
            csnzappendf(buffer, length, "_");
            csnzappendf(buffer, length, language_suffix);
        }
    }
    csnzappendf(buffer, length, k_font_package_suffix);
}

static bool fonts_begin_loading(bool block)
{
    bool success = false;
    char font_master_filename[256];
    get_font_master_filename(g_font_globals.language, font_master_filename, NUMBEROF(font_master_filename));
    font_load(&g_font_globals.package_loading_state, _font_index_none, font_master_filename, block);
    success = true;
    return success;
}

static void fonts_close(void)
{
    assert_tag_debug_untracked_jul_11_2011(1028, g_font_globals.initialized);
    font_close_loaded_file(&g_font_globals.package_loading_state);
    memset(&g_font_globals.package_loading_state, 0, sizeof(g_font_globals.package_loading_state));
    memset(&g_font_globals.package_loading_state, 0, sizeof(g_font_globals.package_loading_state));
    g_font_globals.package_file_header = 0;
}

static void font_loading_idle(void)
{
    bool failed = g_font_globals.fonts_unavailable;

    assert_tag_debug_untracked_jul_11_2011(1065, g_font_globals.initialized);
    assert_tag_debug_untracked_jul_11_2011(1066, !font_in_emergency_mode());

    font_load_idle(&g_font_globals.package_loading_state, &failed);
    if (failed)
    {
        if (g_font_globals.cached_to_hard_drive)
        {
            generate_event(_event_error, "fonts: failed to load fonts from hard drive, marking cached fonts as invalid");
            fonts_invalidate_cached_fonts();
            g_font_globals.cached_to_hard_drive = false;
        }

        if (g_font_globals.failure_retry_count >= k_fonts_max_retry_count)
        {
            if (!g_font_globals.fonts_unavailable)
            {
                generate_event(_event_critical, "fonts: fonts are unavailable after %d retries, marking fonts as permanently unavailable", g_font_globals.failure_retry_count);
                g_font_globals.fonts_unavailable = true;
            }
        }
        else
        {
            g_font_globals.failure_retry_count++;
            generate_event(_event_error, "fonts: failed to load, attempting reload (retry count #%d)", g_font_globals.failure_retry_count);
            font_reload();
        }
    }
}

static void font_load(s_font_loading_state * loading_state, e_font_index font_index, char const * filename, bool blocking)
{
    long priority = blocking ? k_async_priority_blocking_generic : k_async_priority_blocking_below_sound;

    assert_tag_debug_untracked_jul_11_2011(1131, !loading_state->started);
    assert_tag_debug_untracked_jul_11_2011(1132, !loading_state->finished);
    assert_tag_debug_untracked_jul_11_2011(1133, !loading_state->failed);

    csstrnzcpy(loading_state->debug_filename, filename, NUMBEROF(loading_state->debug_filename));
    loading_state->font_index = font_index;
    get_active_font_directory(&loading_state->file_reference);
    file_reference_set_name(&loading_state->file_reference, filename);
    loading_state->started.set(1);

    s_font_loading_task task;
    memset(&task, 0, sizeof(task));
    task.loading_state = loading_state;
    loading_state->task_id = async_task_add(priority, &task, k_async_category_text, font_load_callback, &loading_state->finished);
    if (blocking)
    {
        font_block_until_load_completes(loading_state);
    }
}

static void get_active_font_directory(s_file_reference * file_reference)
{
    if (g_font_globals.cached_to_hard_drive)
    {
        get_hard_drive_font_directory(file_reference);
    }
    else
    {
        get_dvd_font_directory(file_reference);
    }
}

static void font_block_until_load_completes(s_font_loading_state * loading_state)
{
    if (loading_state->started && !loading_state->finished)
    {
        async_task_change_priority(loading_state->task_id, k_async_priority_blocking_generic);
        async_yield_until_done_internal(&loading_state->finished, false, false);
    }
}

static void font_load_idle(s_font_loading_state * loading_state, bool * out_failure_reported)
{
    if (loading_state->finished && loading_state->failed && !*out_failure_reported)
    {
        generate_event(_event_critical, "fonts: font file '%s' failed to load, flushing fonts", loading_state->debug_filename);
        *out_failure_reported = true;
    }
}

static void font_close_loaded_file(s_font_loading_state * loading_state)
{
    font_block_until_load_completes(loading_state);
    if (loading_state->file_open)
    {
        file_close(&loading_state->file_reference);
    }
}

static e_async_completion font_load_callback(void * context)
{
    s_font_loading_task * task = static_cast<s_font_loading_task *>(context);
    s_font_loading_state * loading_state = task->loading_state;
    bool done = false;

    if (!loading_state->file_open)
    {
        unsigned long unused_error_code;
        if (file_open(&loading_state->file_reference, _permission_read_bit, &unused_error_code))
        {
            loading_state->file_open = true;
        }
        else
        {
            generate_event(_event_error, "fonts: couldn't open font file '%s'", loading_state->debug_filename);
            loading_state->failed.set(1);
            done = true;
        }
    }
    else
    {
        bool success = false;
        if (file_read(&loading_state->file_reference, k_font_package_size, false, g_font_globals.header_storage))
        {
            s_font_package_file_header * package_file_header = reinterpret_cast<s_font_package_file_header *>(g_font_globals.header_storage);
            font_package_file_header_byteswap(package_file_header);
            if (font_package_file_header_validate(package_file_header))
            {
                bool font_error = false;
                for (long font_index = 0; font_index < package_file_header->font_count && !font_error; font_index++)
                {
                    if (static_cast<unsigned long>(package_file_header->fonts[font_index].header_offset) >= sizeof(s_font_package_file_header)
                        && static_cast<unsigned long>(package_file_header->fonts[font_index].header_offset) + sizeof(s_font_header) <= static_cast<unsigned long>(package_file_header->header_data_offset + package_file_header->header_data_size))
                    {
                        s_font_header * font_header = static_cast<s_font_header *>(offset_pointer(package_file_header, package_file_header->fonts[font_index].header_offset));
                        font_header_byteswap(font_header);
                        if (font_header_validate(font_header))
                        {
                            if (font_header->kerning_pair_count > 0)
                            {
                                s_kerning_pair * kerning_pairs = static_cast<s_kerning_pair *>(offset_pointer(font_header, font_header->kerning_pairs_offset));
                                font_kerning_pairs_byteswap(kerning_pairs, font_header->kerning_pair_count);
                            }
                        }
                        else
                        {
                            generate_event(_event_error, "fonts: package file font #%d header failed to validate", font_index);
                            font_error = true;
                        }
                    }
                    else
                    {
                        generate_event(
                            _event_error,
                            "fonts: package file font #%d header offset %d (size %d) not valid in [%d, %d+%d]",
                            font_index,
                            package_file_header->fonts[font_index].header_offset,
                            package_file_header->header_data_offset,
                            package_file_header->header_data_offset,
                            package_file_header->header_data_size);
                        font_error = true;
                    }
                }
                {
                    s_font_package_entry * packages = static_cast<s_font_package_entry *>(offset_pointer(package_file_header, package_file_header->package_table_offset));
                    font_package_entries_byteswap(packages, package_file_header->package_table_count);
                }
                if (!font_error)
                {
                    g_font_globals.package_file_header = package_file_header;
                    generate_event(_event_message, "fonts: loaded package file '%s' (%d fonts)", loading_state->debug_filename, package_file_header->font_count);
                    success = true;
                }
            }
            else
            {
                generate_event(_event_error, "fonts: package header failed to validate");
            }
        }
        else
        {
            generate_event(_event_error, "fonts: couldn't read package file header (%d bytes)", k_font_package_size);
        }

        if (!success)
        {
            generate_event(_event_critical, "fonts: unable to load font file '%s', fonts may be unavailable", loading_state->debug_filename);
            loading_state->failed.set(1);
        }
        done = true;
    }

    return done ? _async_completion_retry : _async_completion_done;
}
