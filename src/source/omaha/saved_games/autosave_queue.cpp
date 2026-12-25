/* ---------- headers */

#include "omaha\saved_games\autosave_queue.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\editor\editor_stubs.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_variant.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\cui\cui_buffer.h"
#include "omaha\main\main_game.h"
#include "omaha\saved_games\autosave_queue_tasks.h"
#include "omaha\saved_games\saved_film_manager.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\saved_games\saved_game_files.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_map_variant_blf.h"
#include "omaha\tag_files\files.h"

#include <stddef.h>
#include <time.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\autosave_queue.cpp"

/* ---------- constants */

#define AUTOSAVE_QUEUE_DIRECTORY_PATH "cache1:\\autosave"
#define AUTOSAVE_QUEUE_FILENAME_PREFIX "asq"

enum
{
    k_autosave_queue_maximum_film_size = 500 * 1024 * 1024,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

unsigned long g_max_queue_sizes[k_autosave_queue_type_count] =
{
    600 * 1024, // _autosave_queue_type_game_variant
    800 * 1024, // _autosave_queue_type_map_variant
    1500 * 1024 * 1024, // _autosave_queue_type_film
};

/* ---------- public code */

bool c_recycle_async::submit(c_recycle_async * task, c_async_task<e_async_completion> * out_task)
{
    return async_function_submit(async_function_make(task), 6, 4, out_task);
}

c_recycle_async::c_recycle_async(e_content_item_type type, s_autosave_queue_item * items, unsigned int item_count) :
    m_max_file_size(get_max_file_size(type)),
    m_max_queue_size(get_max_queue_size(type)),
    m_items(items),
    m_item_count(item_count),
    m_total_queue_size(0)
{
    assert_tag_debug_untracked_jul_11_2011(125, m_items);
    for (unsigned int item_index = 0; item_index < m_item_count; item_index++)
    {
        m_total_queue_size += m_items[item_index].file_size;
    }
}

e_async_completion c_recycle_async::operator()(void)
{
    // async.h names these two values the other way round: 1 finishes the task, 0 runs it again
    e_async_completion work_completion = _async_completion_retry;
    if (m_total_queue_size > m_max_queue_size - m_max_file_size || m_item_count >= k_maximum_autosave_queue_items_per_type)
    {
        assert_tag_debug_untracked_jul_11_2011(142, m_item_count);
        unsigned int oldest_item_index = m_item_count;
        unsigned int last_item_index = m_item_count - 1;
        for (unsigned int item_index = 0; item_index < m_item_count; item_index++)
        {
            if (oldest_item_index == m_item_count ||
                file_compare_last_modification_dates(
                    &m_items[oldest_item_index].modification_date,
                    &m_items[item_index].modification_date) > 0)
            {
                oldest_item_index = item_index;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(160, VALID_INDEX(oldest_item_index, m_item_count));
        assert_tag_debug_untracked_jul_11_2011(161, VALID_INDEX(last_item_index, m_item_count));

        s_autosave_queue_item oldest_item = m_items[oldest_item_index];
        m_items[oldest_item_index] = m_items[last_item_index];
        m_items[last_item_index] = oldest_item;
        m_item_count--;

        assert_tag_debug_untracked_jul_11_2011(170, m_total_queue_size >= oldest_item.file_size);
        m_total_queue_size -= oldest_item.file_size;

        if (file_delete(&oldest_item.file))
        {
            s_static_string<256> path;
            generate_event(
                _event_message,
                "autosave_queue:recycle_async: deleting \"%s\" to make room",
                file_reference_get_path(&oldest_item.file, path.get_buffer(), 256));
        }
        else
        {
            s_static_string<256> path;
            generate_event(
                _event_error,
                "autosave_queue:recycle_async: failed to delete \"%s\"",
                file_reference_get_path(&oldest_item.file, path.get_buffer(), 256));
        }
        work_completion = _async_completion_done;
    }
    return work_completion;
}

void autosave_queue_initialize(void)
{
    s_file_reference directory;
    file_reference_create_from_path(&directory, AUTOSAVE_QUEUE_DIRECTORY_PATH, true);
    if (!file_create_parent_directories_if_not_present(&directory))
    {
        generate_event(
            _event_warning,
            "autosave_queue: failed to locate/create directory \"%s\"",
            AUTOSAVE_QUEUE_DIRECTORY_PATH);
    }
}

void autosave_queue_dispose(void)
{
}

void autosave_queue_initialize_for_new_map(void)
{
    if (game_options_valid() && !game_is_ui_shell() && !main_game_reset_in_progress() && !game_in_editor())
    {
        bool save_map_variant = game_is_multiplayer() && !game_engine_is_sandbox();
        bool save_game_variant = save_map_variant || game_is_survival();

        delete_temp_files_async_blocking();
        if (!game_is_playback() || saved_film_manager_snippets_available())
        {
            make_free_space(_content_item_type_film);
        }
        if (save_map_variant)
        {
            make_free_space(_content_item_type_map_variant);
            save_current_map_variant();
        }
        if (save_game_variant)
        {
            make_free_space(_content_item_type_game_variant);
            save_current_game_variant();
        }
    }
}

void autosave_queue_dispose_from_old_map(void)
{
}

void autosave_queue_free_up_space(void)
{
    delete_temp_files_async_blocking();
    make_free_space(_content_item_type_film);
    make_free_space(_content_item_type_map_variant);
    make_free_space(_content_item_type_game_variant);
}

char const * autosave_queue_get_directory_path(void)
{
    char const * directory_path = NULL;
    directory_path = AUTOSAVE_QUEUE_DIRECTORY_PATH;
    return directory_path;
}

char const * autosave_queue_get_filename_prefix(void)
{
    char const * filename_prefix = NULL;
    filename_prefix = AUTOSAVE_QUEUE_FILENAME_PREFIX;
    return filename_prefix;
}

/* ---------- private code */

void save_current_map_variant(void)
{
    assert_tag_debug_untracked_jul_11_2011(346, game_is_multiplayer());

    s_autosave_queue_item items[k_maximum_autosave_queue_items_per_type];
    s_game_options const * current_game_options = game_options_get();
    c_map_variant map_variant;
    if (game_engine_is_sandbox())
    {
        if (!game_engine_sandbox_legal_status(false))
        {
            return;
        }
        map_variant.rebuild_from(game_engine_get_runtime_map_variant());
        if (ustrlen(map_variant.get_name()) == 0)
        {
            map_variant.set_name(current_game_options->map_variant.get_const()->get_name());
        }
    }
    else
    {
        map_variant.rebuild_from(current_game_options->map_variant.get_const());
    }

    unsigned int item_count = 0;
    enumerate_async_blocking(_content_item_type_map_variant, items, k_maximum_autosave_queue_items_per_type, &item_count);

    unsigned int newest_item_index = item_count;
    for (unsigned int item_index = 0; item_index < item_count; item_index++)
    {
        if (newest_item_index == item_count ||
            file_compare_last_modification_dates(
                &items[item_index].modification_date,
                &items[newest_item_index].modification_date) > 0)
        {
            newest_item_index = item_index;
        }
    }

    if (newest_item_index == item_count || map_variant.get_unique_id() != items[newest_item_index].metadata.general.uid)
    {
        s_blffile_map_variant blffile;
        s_content_item_metadata * metadata = reinterpret_cast<s_content_item_metadata *>(
            reinterpret_cast<unsigned char *>(&blffile) + offsetof(s_blffile_saved_game_file, content_header.metadata));
        c_static_string<256> filename;

        *metadata = *map_variant.get_metadata();
        blffile.variant.encode_from(&map_variant);
        blffile.end_of_file.authentication_data_size =
            reinterpret_cast<char const *>(&blffile.end_of_file) - reinterpret_cast<char const *>(&blffile);
        autosave_queue_generate_new_filename(_content_item_type_map_variant, &filename);

        s_file_reference file_reference;
        file_reference_create_from_path(&file_reference, filename.get_string(), false);
        c_saved_game_file_save_utility_drive_buffer_async utility_drive_save_async(&blffile, sizeof(blffile));
        c_async_task<e_async_pending_bool> async_task;
        if (c_saved_game_file_save_utility_drive_buffer_async::submit(&utility_drive_save_async, &file_reference, NULL, &async_task))
        {
            async_task.yield_until_done();
        }
        else
        {
            generate_event(_event_error, "autosave_queue:save_current_map_variant: failed to submit save task");
        }
    }
}

void autosave_queue_generate_new_filename(e_content_item_type type, c_static_string<256> * out_filename)
{
    out_filename->set(autosave_queue_get_directory_path());
    out_filename->append("\\");
    out_filename->append_print("asq%016lX%s", time(NULL), saved_game_files_get_extension_for_type(type, false));
}

void save_current_game_variant(void)
{
    assert_tag_debug_untracked_jul_11_2011(432, (game_is_multiplayer() && !game_engine_is_sandbox()) || game_is_survival());

    s_game_options const * current_game_options = game_options_get();
    c_game_variant const * game_variant = &current_game_options->game_variant;

    unsigned int item_count = 0;
    s_autosave_queue_item items[k_maximum_autosave_queue_items_per_type];
    enumerate_async_blocking(_content_item_type_game_variant, items, k_maximum_autosave_queue_items_per_type, &item_count);

    unsigned int newest_item_index = item_count;
    for (unsigned int item_index = 0; item_index < item_count; item_index++)
    {
        if (newest_item_index == item_count ||
            file_compare_last_modification_dates(
                &items[item_index].modification_date,
                &items[newest_item_index].modification_date) > 0)
        {
            newest_item_index = item_index;
        }
    }

    if (newest_item_index == item_count || game_variant->get_unique_id() != items[newest_item_index].metadata.general.uid)
    {
        s_blffile_game_variant blffile;
        s_content_item_metadata * metadata = reinterpret_cast<s_content_item_metadata *>(
            reinterpret_cast<unsigned char *>(&blffile) + offsetof(s_blffile_saved_game_file, content_header.metadata));
        c_static_string<256> filename;

        *metadata = *game_variant->get_active_variant()->get_metadata();
        blffile.end_of_file.authentication_data_size =
            reinterpret_cast<char const *>(&blffile.end_of_file) - reinterpret_cast<char const *>(&blffile);
        blffile.variant.encode_from(game_variant);
        autosave_queue_generate_new_filename(_content_item_type_game_variant, &filename);

        s_file_reference file_reference;
        file_reference_create_from_path(&file_reference, filename.get_string(), false);
        c_saved_game_file_save_utility_drive_buffer_async utility_drive_save_async(&blffile, sizeof(blffile));
        c_async_task<e_async_pending_bool> async_task;
        if (c_saved_game_file_save_utility_drive_buffer_async::submit(&utility_drive_save_async, &file_reference, NULL, &async_task))
        {
            async_task.yield_until_done();
        }
        else
        {
            generate_event(_event_error, "autosave_queue:save_current_game_variant: failed to submit save task");
        }
    }
}

unsigned long get_max_file_size(e_content_item_type type)
{
    unsigned long max_file_size = 0;
    switch (type)
    {
    case _content_item_type_film:
        max_file_size = k_autosave_queue_maximum_film_size;
        break;
    case _content_item_type_map_variant:
        max_file_size = sizeof(s_blffile_map_variant);
        break;
    case _content_item_type_game_variant:
        max_file_size = sizeof(s_blffile_game_variant);
        break;
    }
    return max_file_size;
}

unsigned long get_max_queue_size(e_content_item_type type)
{
    e_autosave_queue_type queue_type = get_queue_type(type);
    assert_tag_debug_untracked_jul_11_2011(521, VALID_INDEX(queue_type, k_autosave_queue_type_count));
    return g_max_queue_sizes[queue_type];
}

e_autosave_queue_type get_queue_type(e_content_item_type type)
{
    e_autosave_queue_type queue_type = k_autosave_queue_type_none;
    switch (type)
    {
    case _content_item_type_film:
        queue_type = _autosave_queue_type_film;
        break;
    case _content_item_type_map_variant:
        queue_type = _autosave_queue_type_map_variant;
        break;
    case _content_item_type_game_variant:
        queue_type = _autosave_queue_type_game_variant;
        break;
    }
    return queue_type;
}

void delete_temp_files_async_blocking(void)
{
    c_async_task<void> async_task;
    if (async_function_submit(async_function_make(delete_temp_files), 6, 4, &async_task))
    {
        async_task.yield_until_done();
    }
    else
    {
        generate_event(_event_error, "autosave_queue:delete_temp_files_async_blocking: failed to submit delete_temp_files task");
    }
}

void delete_temp_files(void)
{
    s_find_file_data find_file_data;
    s_file_reference file;
    s_file_reference directory;

    file_reference_create_from_path(&directory, autosave_queue_get_directory_path(), true);
    find_files_start_with_search_spec(&find_file_data, 0, &directory, "*.temp");
    while (find_files_next(&find_file_data, &file, NULL))
    {
        file_delete(&file);
    }
    find_files_end(&find_file_data);
}

void enumerate_async_blocking(e_content_item_type type, s_autosave_queue_item * out_items, unsigned int max_item_count, unsigned int * out_item_count)
{
    c_autosave_queue_enumerate_async enumerate_async(type, out_items, max_item_count, out_item_count);
    c_async_task<e_async_completion> async_task;
    if (c_autosave_queue_enumerate_async::submit(&enumerate_async, NULL, &async_task))
    {
        async_task.yield_until_done();
    }
    else
    {
        generate_event(_event_error, "autosave_queue:enumerate_async_blocking: failed to submit enumerate task");
    }
}

void make_free_space(e_content_item_type type)
{
    unsigned int item_count = 0;
    s_autosave_queue_item items[2 * k_maximum_autosave_queue_items_per_type];
    enumerate_async_blocking(type, items, 2 * k_maximum_autosave_queue_items_per_type, &item_count);
    recycle_async_blocking(type, items, item_count);
}

void recycle_async_blocking(e_content_item_type type, s_autosave_queue_item * items, unsigned int item_count)
{
    c_recycle_async recycle_async(type, items, item_count);
    c_async_task<e_async_completion> async_task;
    if (c_recycle_async::submit(&recycle_async, &async_task))
    {
        async_task.yield_until_done();
    }
    else
    {
        generate_event(_event_error, "autosave_queue:recycle_async_blocking: failed to submit recycle task");
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
