/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\async_io_windows.h"
#include "omaha\cseries\async_spasm.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\text\font_cache.h"
#include "omaha\text\font_group.h"
#include "omaha\text\font_loading.h"
#include "omaha\text\font_package_cache.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\text\\font_package_cache.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static bool font_package_do_work(bool block, s_font_package_cache_entry * entry);
static void font_package_clear(s_font_package_cache_entry * entry);
static bool font_package_make_ready(s_font_package * package);
static void font_package_cache_update_status_lines(void);

/* ---------- globals */

/* ---------- private variables */

static s_font_package_cache g_font_package_cache;

/* ---------- public code */

void font_package_cache_new(void)
{
    long entry_index;
    c_font_cache_scope_lock __local_font_cache_scope_lock;
    assert_tag_debug_untracked_jul_11_2011(92, !g_font_package_cache.initialized.peek());
    g_font_package_cache.time = 0;
    g_font_package_cache.busy_countdown = k_font_package_busy_countdown_initial;
    for (entry_index = 0; entry_index < NUMBEROF(g_font_package_cache.entries); entry_index++)
    {
        s_font_package_cache_entry * entry = &g_font_package_cache.entries[entry_index];
        font_package_clear(entry);
    }
    g_font_package_cache.initialized.set(1);
    status_lines_initialize(g_font_package_cache.status_lines, &g_font_cache_status, k_package_cache_status_line_count);
}

void font_package_cache_delete(void)
{
    c_font_cache_scope_lock __local_font_cache_scope_lock;
    if (g_font_package_cache.initialized.peek())
    {
        if (!font_in_emergency_mode())
        {
            font_package_cache_flush();
        }
        g_font_package_cache.initialized.set(0);
    }
}

void font_package_cache_idle(void)
{
    bool busy = false;
    c_font_cache_scope_lock __local_font_cache_scope_lock;
    if (g_font_package_cache.initialized.peek() && !font_in_emergency_mode())
    {
        g_font_package_cache.time++;
        for (long entry_index = 0; entry_index < NUMBEROF(g_font_package_cache.entries); entry_index++)
        {
            busy = font_package_do_work(false, &g_font_package_cache.entries[entry_index]) || busy;
        }
        if (g_font_cache_status)
        {
            font_package_cache_update_status_lines();
        }
    }
    if (busy)
    {
        if (g_font_package_cache.busy_countdown < k_font_package_busy_countdown_active)
        {
            g_font_package_cache.busy_countdown = k_font_package_busy_countdown_active;
        }
    }
    else if (g_font_package_cache.busy_countdown > 0)
    {
        g_font_package_cache.busy_countdown--;
    }
}

void font_package_cache_flush(void)
{
    long entry_index;
    c_font_cache_scope_lock __local_font_cache_scope_lock;
    assert_tag_debug_untracked_jul_11_2011(189, !font_in_emergency_mode());
    for (entry_index = 0; entry_index < NUMBEROF(g_font_package_cache.entries); entry_index++)
    {
        s_font_package_cache_entry * entry = &g_font_package_cache.entries[entry_index];
        if (async_task_id_is_valid(entry->async_task))
        {
            font_package_do_work(true, entry);
            assert_tag_debug_untracked_jul_11_2011(199, !async_task_id_is_valid(entry->async_task));
        }
        entry->package_index = NONE;
        entry->status = _font_package_unavailable;
    }
    g_font_package_cache.busy_countdown = k_font_package_busy_countdown_active;
}

e_font_package_status font_package_get(
    long package_index,
    c_font_cache_flags flags,
    unsigned long requesting_key,
    s_font_package const ** out_package)
{
    c_font_cache_scope_lock __local_font_cache_scope_lock;
    s_font_package_file_header const * package_header = font_get_package_header_internal();
    s_font_package_cache_entry * entry = NULL;
    e_font_package_status status = _font_package_unavailable;
    bool block = flags.test(_font_cache_block_bit);

    assert_tag_debug_untracked_jul_11_2011(225, package_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(226, out_package);
    *out_package = NULL;
    assert_tag_debug_untracked_jul_11_2011(229, !font_in_emergency_mode());

    if (package_header != NULL)
    {
        if (package_index >= 0 && package_index < package_header->package_table_count)
        {
            for (long entry_index = 0; entry_index < NUMBEROF(g_font_package_cache.entries); entry_index++)
            {
                s_font_package_cache_entry * test_entry = &g_font_package_cache.entries[entry_index];
                if (test_entry->package_index == package_index)
                {
                    entry = test_entry;
                    break;
                }
                else if (!flags.test(_font_cache_load_bit))
                {
                }
                else
                {
                    bool can_evict = true;
                    if (!block && test_entry->package_index != NONE)
                    {
                        if (async_task_id_is_valid(test_entry->async_task))
                        {
                            can_evict = false;
                        }
                        else if (test_entry->package_loaded_time != NONE &&
                            g_font_package_cache.time - test_entry->package_loaded_time < k_font_package_minimum_eviction_time)
                        {
                            can_evict = false;
                        }
                    }
                    if (can_evict &&
                        (entry == NULL ||
                        (!async_task_id_is_valid(test_entry->async_task) && async_task_id_is_valid(entry->async_task)) ||
                        test_entry->package_last_used_time < entry->package_last_used_time))
                    {
                        entry = test_entry;
                    }
                }
            }

            if (entry != NULL)
            {
                if (entry->package_index != package_index)
                {
                    e_font_index font_index = static_cast<e_font_index>((requesting_key >> 16) & 0xFFFF);
                    long utf_character = requesting_key & 0xFFFF;
                    generate_event(
                        _event_status,
                        "font_cache: %05d@%05d package #%3d alloc%3d load%3d age%3d evicted for package #%d by font #%d/%s/0x%04X (%c)%s",
                        g_font_package_cache.load_count,
                        g_font_package_cache.time,
                        entry->package_index,
                        g_font_package_cache.time - entry->package_allocation_time,
                        g_font_package_cache.time - entry->package_loaded_time,
                        g_font_package_cache.time - entry->package_last_used_time,
                        package_index,
                        font_index,
                        font_get_debug_name(font_index),
                        utf_character,
                        (utf_character <= 0x7F) ? utf_character : '?',
                        flags.test(_font_cache_predicted_bit) ? " (predicted)" : "",
                        flags.test(_font_cache_block_bit) ? " (blocking)" : "");

                    if (async_task_id_is_valid(entry->async_task))
                    {
                        assert_tag_debug_untracked_jul_11_2011(308, block);
                        font_package_do_work(block, entry);
                    }
                    font_package_clear(entry);
                    entry->package_index = package_index;
                    entry->package_allocation_time = g_font_package_cache.time;
                    entry->package_loaded_time = NONE;
                    entry->status = _font_package_unavailable;
                }
                font_package_do_work(block, entry);
                entry->package_last_used_time = g_font_package_cache.time;
                status = entry->status;
                if (status == _font_package_ready)
                {
                    *out_package = reinterpret_cast<s_font_package const *>(entry->package);
                }
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(337, !block);
                status = _font_package_delayed_loading;
            }
        }
        else
        {
            generate_event(_event_error, "fonts: invalid package index #%d (package file has %d packages)", package_index, package_header->package_table_count);
            status = _font_package_unavailable;
        }
    }
    else
    {
        generate_event(_event_error, "fonts: package index #%d requested but no package file loaded", package_index);
        status = _font_package_unavailable;
    }

    if (block)
    {
        assert_tag_debug_untracked_jul_11_2011(357, status==_font_package_unavailable || status==_font_package_ready);
    }

    return status;
}

bool font_package_cache_busy(void)
{
    c_font_cache_scope_lock __local_font_cache_scope_lock;
    bool busy = g_font_package_cache.busy_countdown != 0;
    return busy;
}

/* ---------- private code */

static bool font_package_do_work(bool block, s_font_package_cache_entry * entry)
{
    assert_tag_debug_untracked_jul_11_2011(381, font_cache_locked());
    bool async_task_complete = entry->async_task_complete.peek() != 0;

    if (entry->package_index != NONE)
    {
        if (!async_task_id_is_valid(entry->async_task) && !async_task_complete)
        {
            long priority = k_async_priority_important_non_blocking;
            long file_offset = (entry->package_index + 1) * k_font_package_size;
            s_file_handle package_file_handle;
            assert_tag_debug_untracked_jul_11_2011(398, entry->status==_font_package_unavailable);
            if (font_get_package_file_handle(&package_file_handle))
            {
                entry->async_task = async_read_position(
                    package_file_handle,
                    entry->package,
                    k_font_package_size,
                    static_cast<unsigned long>(file_offset),
                    k_async_category_text,
                    priority,
                    &entry->async_task_bytes_read,
                    &entry->async_task_complete);
                if (async_task_id_is_valid(entry->async_task))
                {
                    entry->status = _font_package_loading;
                    g_font_package_cache.load_count++;
                }
                else
                {
                    generate_event(_event_error, "fonts: unable to allocate async task, failed to load package index #%d", entry->package_index);
                    entry->async_task_complete.set(1);
                    async_task_complete = true;
                }
            }
            else
            {
                generate_event(_event_error, "fonts: couldn't get package file handle, failed to load package #%d", entry->package_index);
                entry->async_task_complete.set(1);
                async_task_complete = true;
            }
        }

        if (block && async_task_id_is_valid(entry->async_task))
        {
            async_task_change_priority(entry->async_task, k_async_priority_blocking_generic);
            async_yield_until_done_internal(&entry->async_task_complete, false, false);
            async_task_complete = true;
        }

        if (async_task_id_is_valid(entry->async_task) && async_task_complete)
        {
            long bytes_read = entry->async_task_bytes_read.peek();
            entry->async_task = k_invalid_async_task_id;
            if (bytes_read == sizeof(entry->package))
            {
                s_font_package * package = reinterpret_cast<s_font_package *>(entry->package);
                if (font_package_make_ready(package))
                {
                    entry->status = _font_package_ready;
                    entry->package_loaded_time = g_font_package_cache.time;
                }
                else
                {
                    generate_event(_event_error, "fonts: invalid package data after read, failed to load package #%d", entry->package_index);
                    entry->status = _font_package_unavailable;
                    entry->async_task_complete.set(1);
                    async_task_complete = true;
                }
            }
            else
            {
                generate_event(_event_error, "fonts: async task read %d bytes != %d bytes, failed to load package #%d", bytes_read, k_font_package_size, entry->package_index);
                entry->status = _font_package_unavailable;
                entry->async_task_complete.set(1);
                async_task_complete = true;
            }
        }
    }

    if (entry->package_index == NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(476, !async_task_id_is_valid(entry->async_task));
        assert_tag_debug_untracked_jul_11_2011(477, entry->status==_font_package_unavailable);
    }
    else if (!async_task_complete)
    {
        assert_tag_debug_untracked_jul_11_2011(481, async_task_id_is_valid(entry->async_task));
        assert_tag_debug_untracked_jul_11_2011(482, entry->status==_font_package_loading);
        assert_tag_debug_untracked_jul_11_2011(483, !block);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(487, !async_task_id_is_valid(entry->async_task));
        assert_tag_debug_untracked_jul_11_2011(488, entry->status==_font_package_unavailable || entry->status==_font_package_ready);
    }

    return !async_task_complete && async_task_id_is_valid(entry->async_task);
}

static void font_package_clear(s_font_package_cache_entry * entry)
{
    assert_tag_debug_untracked_jul_11_2011(498, entry);
    assert_tag_debug_untracked_jul_11_2011(499, g_font_package_cache.initialized.peek()==0 || !async_task_id_is_valid(entry->async_task));
    entry->package_index = NONE;
    entry->package_last_used_time = 0;
    entry->async_task = k_invalid_async_task_id;
    entry->async_task_bytes_read.set(0);
    entry->async_task_complete.set(0);
    entry->status = _font_package_unavailable;
    memset(entry->package, 0xDD, k_font_package_size);
}

static bool font_package_make_ready(s_font_package * package)
{
    long character_index;
    bool success = true;
    font_package_header_byteswap(package);
    if (font_package_header_validate(package))
    {
        for (character_index = 0; character_index < package->table_count && success; character_index++)
        {
            s_font_character * character;
            long character_offset;
            s_font_package_character * package_character;
            long package_offset;
            package_offset = package->table_offset + character_index * sizeof(s_font_package_character);
            package_character = static_cast<s_font_package_character *>(offset_pointer(package, package_offset));
            assert_tag_debug_untracked_jul_11_2011(532, package_offset>=sizeof(s_font_package) && package_offset+sizeof(s_font_package_character)<=k_font_package_size);
            font_package_character_byteswap(package_character);
            if (font_package_character_validate(package, package_character))
            {
                character_offset = package_character->offset;
                assert_tag_debug_untracked_jul_11_2011(537, character_offset>=sizeof(s_font_package) && character_offset+sizeof(s_font_character)<=k_font_package_size);
                character = static_cast<s_font_character *>(offset_pointer(package, character_offset));
                font_character_byteswap(character);
                if (font_character_validate(character))
                {
                    if (character->packed_size > 0 && character_offset + character->packed_size <= package->data_offset + package->data_size)
                    {
                    }
                    else
                    {
                        generate_event(
                            _event_error,
                            "fonts: font package character #%d offset %d size %d out of range in [%d, %d+%d]",
                            character_index,
                            character_offset,
                            character->packed_size,
                            package->data_offset,
                            package->data_offset,
                            package->data_size);
                        success = false;
                    }
                }
                else
                {
                    generate_event(_event_error, "fonts: font package character header #%d failed to validate", character_index);
                    success = false;
                }
            }
            else
            {
                generate_event(_event_error, "fonts: font package character entry #%d failed to validate", character_index);
                success = false;
            }
        }
    }
    else
    {
        generate_event(_event_error, "fonts: font package header failed to validate");
        success = false;
    }
    return success;
}

static void font_package_cache_update_status_lines(void)
{
    long entry_index;
    char entry_status[64];
    csstrnzcpy(entry_status, "", NUMBEROF(entry_status));
    for (entry_index = 0; entry_index < NUMBEROF(g_font_package_cache.entries); entry_index++)
    {
        char status_character = '?';
        switch (g_font_package_cache.entries[entry_index].status)
        {
        case _font_package_unavailable:
            status_character = 'X';
            break;
        case _font_package_loading:
            status_character = 'L';
            break;
        case _font_package_ready:
            status_character = 'R';
            break;
        default:
            break;
        }
        csnzappendf(entry_status, NUMBEROF(entry_status), " %3d/%c", g_font_package_cache.entries[entry_index].package_index, status_character);
    }
    status_line_printf(&g_font_package_cache.status_lines[0], "packages%s", entry_status);
    status_line_printf(&g_font_package_cache.status_lines[1], "loaded %d", g_font_package_cache.load_count);
}
