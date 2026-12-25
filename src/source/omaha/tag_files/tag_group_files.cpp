#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_files.cpp"
/* ---------- headers */

#include "omaha\tag_files\tag_group_files.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\debug_memory\debug_memory_allocators.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\runtime_platform.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\monolithic_tag_file_backend.h"
#include "omaha\tag_files\patched_tag_file_backend.h"
#include "omaha\tag_files\single_tag_file_backend.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_file_layout_persist.h"
#include "omaha\tag_files\tag_resource_runtime.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_tag_file_shim_backend const g_single_file_tag_file_backend =
{
    tag_files_new_single_file_open,
    tag_files_new_single_file_close,
    tag_files_new_get_total_bytes_read,
    tag_files_new_dump_allocation_profile,
    tag_file_new_read_only,
    tag_file_new_get_last_modification_date,
    tag_file_new_set_writeable,
    tag_file_new_checksum,
    tag_file_new_exists,
    tag_files_new_get_root_directory_path,
    tag_file_new_get_file_reference,
    tag_file_new_get_name_and_group_tag_from_path,
    tag_load_from_backend_new,
    tag_save_to_backend_new,
    tag_file_new_try_to_read,
    tag_files_new_pin_layout_cache,
    tag_files_new_unpin_layout_cache,
    tag_files_new_support_async_data_shim,
    tag_files_new_async_data_available_shim,
    tag_file_new_async_read,
    tag_file_new_has_async_data,
    tag_files_new_predict_load,
    tag_files_new_predict_load_from_block,
    tag_files_new_predict_load_finished,
    tag_files_new_backend_supports_alternate_streams,
    tag_files_new_can_load_tags,
    tag_files_new_sync_initialize,
    tag_files_new_sync_dispose,
    tag_files_new_sync_idle,
    tag_files_new_sync_tags_changed,
    tag_files_new_sync_get_difference_iterator,
    tag_files_new_sync_dispose_difference_iterator,
    tag_files_new_sync_reload_begin,
    tag_files_new_sync_reload_end,
    tag_files_new_set_cache_file_output,
    tag_files_new_close_cache_file_output,
};

s_tag_file_shim_backend const g_monolithic_tag_file_backend =
{
    tag_files_new_monolithic_open,
    tag_files_new_monolithic_close,
    tag_files_new_get_total_bytes_read,
    tag_files_new_dump_allocation_profile,
    tag_file_new_read_only,
    tag_file_new_get_last_modification_date,
    tag_file_new_set_writeable,
    tag_file_new_checksum,
    tag_file_new_exists,
    tag_files_new_get_root_directory_path,
    tag_file_new_get_file_reference,
    tag_file_new_get_name_and_group_tag_from_path,
    tag_load_from_backend_new,
    tag_save_to_backend_new,
    tag_file_new_try_to_read,
    tag_files_new_pin_layout_cache,
    tag_files_new_unpin_layout_cache,
    tag_files_new_support_async_data_shim,
    tag_files_new_async_data_available_shim,
    tag_file_new_async_read,
    tag_file_new_has_async_data,
    tag_files_new_predict_load,
    tag_files_new_predict_load_from_block,
    tag_files_new_predict_load_finished,
    tag_files_new_backend_supports_alternate_streams,
    tag_files_new_can_load_tags,
    tag_files_new_sync_initialize,
    tag_files_new_sync_dispose,
    tag_files_new_sync_idle,
    tag_files_new_sync_tags_changed,
    tag_files_new_sync_get_difference_iterator,
    tag_files_new_sync_dispose_difference_iterator,
    tag_files_new_sync_reload_begin,
    tag_files_new_sync_reload_end,
    tag_files_new_set_cache_file_output,
    tag_files_new_close_cache_file_output,
};

s_tag_file_shim_backend const g_xbox_monolithic_tag_file_backend =
{
    tag_files_new_monolithic_xbox_open,
    tag_files_new_monolithic_close,
    tag_files_new_get_total_bytes_read,
    tag_files_new_dump_allocation_profile,
    tag_file_new_read_only,
    tag_file_new_get_last_modification_date,
    tag_file_new_set_writeable,
    tag_file_new_checksum,
    tag_file_new_exists,
    tag_files_new_get_root_directory_path,
    tag_file_new_get_file_reference,
    tag_file_new_get_name_and_group_tag_from_path,
    tag_load_from_backend_new,
    tag_save_to_backend_new,
    tag_file_new_try_to_read,
    tag_files_new_pin_layout_cache,
    tag_files_new_unpin_layout_cache,
    tag_files_new_support_async_data_shim,
    tag_files_new_async_data_available_shim,
    tag_file_new_async_read,
    tag_file_new_has_async_data,
    tag_files_new_predict_load,
    tag_files_new_predict_load_from_block,
    tag_files_new_predict_load_finished,
    tag_files_new_backend_supports_alternate_streams,
    tag_files_new_can_load_tags,
    tag_files_new_sync_initialize,
    tag_files_new_sync_dispose,
    tag_files_new_sync_idle,
    tag_files_new_sync_tags_changed,
    tag_files_new_sync_get_difference_iterator,
    tag_files_new_sync_dispose_difference_iterator,
    tag_files_new_sync_reload_begin,
    tag_files_new_sync_reload_end,
    tag_files_new_set_cache_file_output,
    tag_files_new_close_cache_file_output,
};

s_tag_file_shim_backend const g_cache_file_builder_tag_file_backend =
{
    tag_files_new_cache_file_builder_single_open,
    tag_files_new_cache_file_builder_single_close,
    tag_files_new_get_total_bytes_read,
    tag_files_new_dump_allocation_profile,
    tag_file_new_read_only,
    tag_file_new_get_last_modification_date,
    tag_file_new_set_writeable,
    tag_file_new_checksum,
    tag_file_new_exists,
    tag_files_new_get_root_directory_path,
    tag_file_new_get_file_reference,
    tag_file_new_get_name_and_group_tag_from_path,
    tag_load_from_backend_new,
    tag_save_to_backend_new,
    tag_file_new_try_to_read,
    tag_files_new_pin_layout_cache,
    tag_files_new_unpin_layout_cache,
    tag_files_new_support_async_data_shim,
    tag_files_new_async_data_available_shim,
    tag_file_new_async_read,
    tag_file_new_has_async_data,
    tag_files_new_predict_load,
    tag_files_new_predict_load_from_block,
    tag_files_new_predict_load_finished,
    tag_files_new_backend_supports_alternate_streams,
    tag_files_new_can_load_tags,
    tag_files_new_sync_initialize,
    tag_files_new_sync_dispose,
    tag_files_new_sync_idle,
    tag_files_new_sync_tags_changed,
    tag_files_new_sync_get_difference_iterator,
    tag_files_new_sync_dispose_difference_iterator,
    tag_files_new_sync_reload_begin,
    tag_files_new_sync_reload_end,
    tag_files_new_set_cache_file_output,
    tag_files_new_close_cache_file_output,
};

s_tag_file_shim_backend const g_cache_file_shared_tag_file_backend =
{
    tag_files_new_cache_file_builder_shared_open,
    tag_files_new_cache_file_builder_shared_close,
    tag_files_new_get_total_bytes_read,
    tag_files_new_dump_allocation_profile,
    tag_file_new_read_only,
    tag_file_new_get_last_modification_date,
    tag_file_new_set_writeable,
    tag_file_new_checksum,
    tag_file_new_exists,
    tag_files_new_get_root_directory_path,
    tag_file_new_get_file_reference,
    tag_file_new_get_name_and_group_tag_from_path,
    tag_load_from_backend_new,
    tag_save_to_backend_new,
    tag_file_new_try_to_read,
    tag_files_new_pin_layout_cache,
    tag_files_new_unpin_layout_cache,
    tag_files_new_support_async_data_shim,
    tag_files_new_async_data_available_shim,
    tag_file_new_async_read,
    tag_file_new_has_async_data,
    tag_files_new_predict_load,
    tag_files_new_predict_load_from_block,
    tag_files_new_predict_load_finished,
    tag_files_new_backend_supports_alternate_streams,
    tag_files_new_can_load_tags,
    tag_files_new_sync_initialize,
    tag_files_new_sync_dispose,
    tag_files_new_sync_idle,
    tag_files_new_sync_tags_changed,
    tag_files_new_sync_get_difference_iterator,
    tag_files_new_sync_dispose_difference_iterator,
    tag_files_new_sync_reload_begin,
    tag_files_new_sync_reload_end,
    tag_files_new_set_cache_file_output,
    tag_files_new_close_cache_file_output,
};

s_tag_file_shim_backend const g_cache_file_campaign_tag_file_backend =
{
    tag_files_new_cache_file_builder_campaign_open,
    tag_files_new_cache_file_builder_campaign_close,
    tag_files_new_get_total_bytes_read,
    tag_files_new_dump_allocation_profile,
    tag_file_new_read_only,
    tag_file_new_get_last_modification_date,
    tag_file_new_set_writeable,
    tag_file_new_checksum,
    tag_file_new_exists,
    tag_files_new_get_root_directory_path,
    tag_file_new_get_file_reference,
    tag_file_new_get_name_and_group_tag_from_path,
    tag_load_from_backend_new,
    tag_save_to_backend_new,
    tag_file_new_try_to_read,
    tag_files_new_pin_layout_cache,
    tag_files_new_unpin_layout_cache,
    tag_files_new_support_async_data_shim,
    tag_files_new_async_data_available_shim,
    tag_file_new_async_read,
    tag_file_new_has_async_data,
    tag_files_new_predict_load,
    tag_files_new_predict_load_from_block,
    tag_files_new_predict_load_finished,
    tag_files_new_backend_supports_alternate_streams,
    tag_files_new_can_load_tags,
    tag_files_new_sync_initialize,
    tag_files_new_sync_dispose,
    tag_files_new_sync_idle,
    tag_files_new_sync_tags_changed,
    tag_files_new_sync_get_difference_iterator,
    tag_files_new_sync_dispose_difference_iterator,
    tag_files_new_sync_reload_begin,
    tag_files_new_sync_reload_end,
    tag_files_new_set_cache_file_output,
    tag_files_new_close_cache_file_output,
};

s_tag_file_shim_backend const g_simple_patched_tag_file_backend =
{
    tag_files_new_simple_patched_open,
    tag_files_new_simple_patched_close,
    tag_files_new_get_total_bytes_read,
    tag_files_new_dump_allocation_profile,
    tag_file_new_read_only,
    tag_file_new_get_last_modification_date,
    tag_file_new_set_writeable,
    tag_file_new_checksum,
    tag_file_new_exists,
    tag_files_new_get_root_directory_path,
    tag_file_new_get_file_reference,
    tag_file_new_get_name_and_group_tag_from_path,
    tag_load_from_backend_new,
    tag_save_to_backend_new,
    tag_file_new_try_to_read,
    tag_files_new_pin_layout_cache,
    tag_files_new_unpin_layout_cache,
    tag_files_new_support_async_data_shim,
    tag_files_new_async_data_available_shim,
    tag_file_new_async_read,
    tag_file_new_has_async_data,
    tag_files_new_predict_load,
    tag_files_new_predict_load_from_block,
    tag_files_new_predict_load_finished,
    tag_files_new_backend_supports_alternate_streams,
    tag_files_new_can_load_tags,
    tag_files_new_sync_initialize,
    tag_files_new_sync_dispose,
    tag_files_new_sync_idle,
    tag_files_new_sync_tags_changed,
    tag_files_new_sync_get_difference_iterator,
    tag_files_new_sync_dispose_difference_iterator,
    tag_files_new_sync_reload_begin,
    tag_files_new_sync_reload_end,
    tag_files_new_set_cache_file_output,
    tag_files_new_close_cache_file_output,
};

s_tag_file_new_globals g_tag_file_new_globals = { NULL, NULL };
c_allocation_interface *g_tag_file_new_allocator = NULL;
c_tag_group_files_allocation g_backend_tracker_allocator;
c_monolithic_tag_group_files_allocator g_monolithic_tag_allocator;

/* ---------- public code */

void * c_tag_group_files_allocation::allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
{
    void * new_allocation = debug_malloc(size, _debug_memory_none, file, line, NONE, group, type, name);
    generate_event(_event_message, "tags:backend:allocate: %p,%s,%s,%s, %d bytes", new_allocation, group, type, name, size);
    return new_allocation;
}

void c_tag_group_files_allocation::deallocate(void * pointer, char const * file, long line)
{
    generate_event(_event_message, "tags:backend:free: %p", pointer);
    debug_free(pointer, file, line);
}

void tag_group_files_dispose_backend(s_tag_file_backend * old_backend)
{
    assert_tag_debug_untracked_jul_11_2011(848, old_backend==g_tag_file_new_globals.backend);
    tag_files_new_dispose_resource_reader();
}

s_tag_file_backend * tag_group_files_setup_backend(s_tag_file_backend * new_backend)
{
    s_tag_file_backend * old_backend = g_tag_file_new_globals.backend;
    if (g_tag_file_new_globals.backend)
    {
        tag_group_files_dispose_backend(g_tag_file_new_globals.backend);
    }
    g_tag_file_new_globals.backend = new_backend;
    if (g_tag_file_new_globals.backend)
    {
        tag_files_new_initialize_resource_reader();
    }
    return old_backend;
}

void tag_files_new_single_file_open(void)
{
    assert_tag_debug_untracked_jul_11_2011(878, g_tag_file_new_allocator==NULL);
    g_tag_file_new_allocator = &g_backend_tracker_allocator;
    assert_tag_debug_untracked_jul_11_2011(880, g_tag_file_new_allocator!=NULL);
    bool success = create_single_tag_file_backend(g_tag_file_new_allocator, NULL, &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(883, success);
    tag_files_new_initialize_resource_reader();
}

void tag_files_new_single_file_close(void)
{
    assert_tag_debug_untracked_jul_11_2011(893, g_tag_file_new_globals.opened_tag_file==NULL);
    tag_files_new_dispose_resource_reader();
    dispose_single_tag_file_backend(g_tag_file_new_allocator, &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(899, g_tag_file_new_allocator!=NULL);
    g_tag_file_new_allocator = NULL;
    assert_tag_debug_untracked_jul_11_2011(901, g_tag_file_new_allocator==NULL);
}

void tag_files_new_monolithic_open(void)
{
    assert_tag_debug_untracked_jul_11_2011(909, g_tag_file_new_allocator==NULL);
    g_tag_file_new_allocator = &g_backend_tracker_allocator;
    assert_tag_debug_untracked_jul_11_2011(911, g_tag_file_new_allocator!=NULL);
    s_file_reference reference;
    file_reference_create_from_path(&reference, "tag_cache", true);
    bool success = create_monolithic_tag_file_backend(
        g_tag_file_new_allocator,
        &g_monolithic_tag_allocator,
        tag_groups_get_default_dictionary(),
        NULL,
        &reference,
        k_monolithic_tag_file_index_filename,
        false,
        &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(924, success);
    tag_files_new_initialize_resource_reader();
}

void tag_files_new_monolithic_xbox_open(void)
{
    assert_tag_debug_untracked_jul_11_2011(934, g_tag_file_new_allocator==NULL);
    g_tag_file_new_allocator = &g_backend_tracker_allocator;
    assert_tag_debug_untracked_jul_11_2011(936, g_tag_file_new_allocator!=NULL);
    s_file_reference reference;
    file_reference_create_from_path(&reference, "tag_cache", true);
    bool success = create_monolithic_tag_file_backend(
        g_tag_file_new_allocator,
        &g_monolithic_tag_allocator,
        tag_groups_get_default_dictionary(),
        NULL,
        &reference,
        k_monolithic_tag_file_index_filename,
        true,
        &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(949, success);
    tag_files_new_initialize_resource_reader();
}

void tag_files_new_monolithic_close(void)
{
    assert_tag_debug_untracked_jul_11_2011(959, g_tag_file_new_globals.opened_tag_file==NULL);
    tag_files_new_dispose_resource_reader();
    dispose_monolithic_tag_file_backend(g_tag_file_new_allocator, &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(965, g_tag_file_new_allocator!=NULL);
    g_tag_file_new_allocator = NULL;
    assert_tag_debug_untracked_jul_11_2011(967, g_tag_file_new_allocator==NULL);
}

void tag_files_new_cache_file_builder_single_open(void)
{
    assert_tag_debug_untracked_jul_11_2011(975, g_tag_file_new_allocator==NULL);
    g_tag_file_new_allocator = &g_backend_tracker_allocator;
    assert_tag_debug_untracked_jul_11_2011(977, g_tag_file_new_allocator!=NULL);
    bool success = create_cache_file_builder_cache_backend(
        g_tag_file_new_allocator,
        &g_monolithic_tag_allocator,
        tag_groups_get_default_dictionary(),
        _cache_file_cache_type_single,
        NULL,
        &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(986, success);
    tag_files_new_initialize_resource_reader();
}

void tag_files_new_cache_file_builder_single_close(void)
{
    assert_tag_debug_untracked_jul_11_2011(996, g_tag_file_new_globals.opened_tag_file==NULL);
    tag_files_new_dispose_resource_reader();
    dispose_cache_file_builder_cache_backend(g_tag_file_new_allocator, &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(1002, g_tag_file_new_allocator!=NULL);
    g_tag_file_new_allocator = NULL;
    assert_tag_debug_untracked_jul_11_2011(1004, g_tag_file_new_allocator==NULL);
}

void tag_files_new_cache_file_builder_shared_open(void)
{
    assert_tag_debug_untracked_jul_11_2011(1013, g_tag_file_new_allocator==NULL);
    g_tag_file_new_allocator = &g_backend_tracker_allocator;
    assert_tag_debug_untracked_jul_11_2011(1015, g_tag_file_new_allocator!=NULL);
    bool success = create_cache_file_builder_cache_backend(
        g_tag_file_new_allocator,
        &g_monolithic_tag_allocator,
        tag_groups_get_default_dictionary(),
        _cache_file_cache_type_shared,
        NULL,
        &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(1024, success);
    tag_files_new_initialize_resource_reader();
}

void tag_files_new_cache_file_builder_shared_close(void)
{
    assert_tag_debug_untracked_jul_11_2011(1034, g_tag_file_new_globals.opened_tag_file==NULL);
    tag_files_new_dispose_resource_reader();
    dispose_cache_file_builder_cache_backend(g_tag_file_new_allocator, &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(1040, g_tag_file_new_allocator!=NULL);
    g_tag_file_new_allocator = NULL;
    assert_tag_debug_untracked_jul_11_2011(1042, g_tag_file_new_allocator==NULL);
}

void tag_files_new_cache_file_builder_campaign_open(void)
{
    assert_tag_debug_untracked_jul_11_2011(1051, g_tag_file_new_allocator==NULL);
    g_tag_file_new_allocator = &g_backend_tracker_allocator;
    assert_tag_debug_untracked_jul_11_2011(1053, g_tag_file_new_allocator!=NULL);
    bool success = create_cache_file_builder_cache_backend(
        g_tag_file_new_allocator,
        &g_monolithic_tag_allocator,
        tag_groups_get_default_dictionary(),
        _cache_file_cache_type_campaign,
        NULL,
        &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(1062, success);
    tag_files_new_initialize_resource_reader();
}

void tag_files_new_cache_file_builder_campaign_close(void)
{
    assert_tag_debug_untracked_jul_11_2011(1072, g_tag_file_new_globals.opened_tag_file==NULL);
    tag_files_new_dispose_resource_reader();
    dispose_cache_file_builder_cache_backend(g_tag_file_new_allocator, &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(1078, g_tag_file_new_allocator!=NULL);
    g_tag_file_new_allocator = NULL;
    assert_tag_debug_untracked_jul_11_2011(1080, g_tag_file_new_allocator==NULL);
}

void tag_files_new_simple_patched_open(void)
{
    assert_tag_debug_untracked_jul_11_2011(1089, g_tag_file_new_allocator==NULL);
    g_tag_file_new_allocator = &g_backend_tracker_allocator;
    assert_tag_debug_untracked_jul_11_2011(1091, g_tag_file_new_allocator!=NULL);
    bool success = create_simple_patched_backend(
        g_tag_file_new_allocator,
        &g_monolithic_tag_allocator,
        tag_groups_get_default_dictionary(),
        NULL,
        &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(1099, success);
    tag_files_new_initialize_resource_reader();
}

void tag_files_new_simple_patched_close(void)
{
    assert_tag_debug_untracked_jul_11_2011(1109, g_tag_file_new_globals.opened_tag_file==NULL);
    tag_files_new_dispose_resource_reader();
    dispose_cache_file_builder_cache_backend(g_tag_file_new_allocator, &g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(1115, g_tag_file_new_allocator!=NULL);
    g_tag_file_new_allocator = NULL;
    assert_tag_debug_untracked_jul_11_2011(1117, g_tag_file_new_allocator==NULL);
}

void tag_files_new_initialize_resource_reader(void)
{
    assert_tag_debug_untracked_jul_11_2011(1126, g_tag_file_new_globals.backend);
    c_tag_resource_runtime_manager * manager = NULL;
    if (g_tag_file_new_globals.backend->resource_backend)
    {
        manager = g_tag_file_new_globals.backend->resource_backend->get_runtime_manager();
    }
    tag_resource_runtime_set_manager(manager);
}

void tag_files_new_dispose_resource_reader(void)
{
    tag_resource_runtime_set_manager(NULL);
}

c_tag_resource_persist_reader * tag_group_files_get_resource_reader(s_tag_group const * group, char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(1151, g_tag_file_new_globals.backend);
    c_tag_resource_persist_reader * result = NULL;
    if (g_tag_file_new_globals.backend->resource_backend)
    {
        result = g_tag_file_new_globals.backend->resource_backend->get_persist_reader(group, name);
    }
    return result;
}

c_tag_resource_persist_writer * tag_group_files_get_resource_writer(void)
{
    assert_tag_debug_untracked_jul_11_2011(1165, g_tag_file_new_globals.backend);
    c_tag_resource_persist_writer * result = NULL;
    if (g_tag_file_new_globals.backend->resource_backend)
    {
        result = g_tag_file_new_globals.backend->resource_backend->get_persist_writer();
    }
    return result;
}

bool tag_files_new_get_total_bytes_read(unsigned __int64 * out_bytes_read)
{
    assert_tag_debug_untracked_jul_11_2011(1179, g_tag_file_new_globals.backend);
    assert_tag_debug_untracked_jul_11_2011(1180, out_bytes_read);
    bool result = false;
    if (g_tag_file_new_globals.backend->read_backend)
    {
        result = g_tag_file_new_globals.backend->read_backend->get_total_bytes_read(out_bytes_read);
    }
    return result;
}

void tag_files_new_dump_allocation_profile(void)
{
}

bool tag_file_new_read_only(unsigned long group_tag, char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(1266, g_tag_file_new_globals.backend);
    bool result = true;
    if (g_tag_file_new_globals.backend->attribute_backend)
    {
        result = g_tag_file_new_globals.backend->attribute_backend->tag_file_read_only(tag_group_get(group_tag), name);
    }
    return result;
}

bool tag_file_new_get_last_modification_date(unsigned long group_tag, char const * name, s_file_last_modification_date * out_date)
{
    assert_tag_debug_untracked_jul_11_2011(1282, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->attribute_backend)
    {
        result = g_tag_file_new_globals.backend->attribute_backend->tag_file_get_last_modification_date(tag_group_get(group_tag), name, out_date);
    }
    return result;
}

bool tag_file_new_set_writeable(unsigned long group_tag, char const * name, bool writeable)
{
    assert_tag_debug_untracked_jul_11_2011(1298, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->directory_backend)
    {
        result = g_tag_file_new_globals.backend->directory_backend->tag_file_set_writeable(tag_group_get(group_tag), name, writeable);
    }
    return result;
}

bool tag_file_new_checksum(unsigned long group_tag, char const * name, unsigned long * out_checksum)
{
    assert_tag_debug_untracked_jul_11_2011(1314, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->read_backend)
    {
        result = g_tag_file_new_globals.backend->read_backend->tag_file_get_checksum(tag_group_get(group_tag), name, out_checksum);
    }
    return result;
}

bool tag_file_new_exists(unsigned long group_tag, char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(1329, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->read_backend)
    {
        result = g_tag_file_new_globals.backend->read_backend->tag_file_exists(tag_group_get(group_tag), name);
    }
    return result;
}

char const * tag_files_new_get_root_directory_path(void)
{
    assert_tag_debug_untracked_jul_11_2011(1343, g_tag_file_new_globals.backend);
    return g_tag_file_new_globals.backend->directory_backend ? g_tag_file_new_globals.backend->directory_backend->get_root_directory() : NULL;
}

bool tag_file_new_get_file_reference(s_file_reference * out_reference, unsigned long group_tag, char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(1352, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->directory_backend)
    {
        result = g_tag_file_new_globals.backend->directory_backend->tag_file_get_file_reference(tag_group_get(group_tag), name, out_reference);
    }
    return result;
}

bool tag_file_new_get_name_and_group_tag_from_path(char const * path, unsigned long * out_group_tag, char (&out_name)[256])
{
    assert_tag_debug_untracked_jul_11_2011(1368, out_group_tag);
    assert_tag_debug_untracked_jul_11_2011(1369, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->directory_backend)
    {
        s_file_reference file_reference;
        file_reference_create_from_path(&file_reference, path, false);
        c_static_string<256> tag_name;
        s_tag_group const * tag_group;
        result = g_tag_file_new_globals.backend->directory_backend->file_reference_is_tag_file(&file_reference, tag_groups_get_default_dictionary(), &tag_group, &tag_name);
        if (result)
        {
            *out_group_tag = tag_group->group_tag;
            tag_name.copy_to(out_name, NUMBEROF(out_name));
        }
    }
    return result;
}

bool tag_file_new_try_to_read(unsigned long group_tag, char const * name, unsigned long offset, unsigned long size, void * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(1444, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->read_backend)
    {
        result = g_tag_file_new_globals.backend->read_backend->try_to_read_from_tag_file(tag_group_get(group_tag), name, offset, c_basic_buffer<void>(buffer, size));
    }
    return result;
}

void tag_files_new_pin_layout_cache(void)
{
    assert_tag_debug_untracked_jul_11_2011(1458, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->layout_cache_backend)
    {
        g_tag_file_new_globals.backend->layout_cache_backend->pin();
    }
}

void tag_files_new_unpin_layout_cache(void)
{
    assert_tag_debug_untracked_jul_11_2011(1471, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->layout_cache_backend)
    {
        g_tag_file_new_globals.backend->layout_cache_backend->unpin();
    }
}

bool tag_files_new_support_async_data_shim(void)
{
    assert_tag_debug_untracked_jul_11_2011(1484, g_tag_file_new_globals.backend);
    bool result = g_tag_file_new_globals.backend->asynchronous_read_interface != NULL;
    return result;
}

bool tag_files_new_async_data_available_shim(void)
{
    assert_tag_debug_untracked_jul_11_2011(1494, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->asynchronous_read_interface)
    {
        result = g_tag_file_new_globals.backend->asynchronous_read_interface->async_data_available();
    }
    return result;
}

s_async_task_id tag_file_new_async_read(long priority, unsigned long group_tag, char const * name, unsigned long offset, unsigned long size, void * buffer, c_synchronized_int32 * bytes_read, c_synchronized_int32 * done, long category, long flags)
{
    assert_tag_debug_untracked_jul_11_2011(1518, g_tag_file_new_globals.backend);
    s_async_task_id result = k_invalid_async_task_id;
    if (g_tag_file_new_globals.backend->asynchronous_read_interface)
    {
        result = g_tag_file_new_globals.backend->asynchronous_read_interface->read_async(priority, tag_group_get(group_tag), name, offset, size, buffer, bytes_read, done, category, flags);
    }
    return result;
}

bool tag_file_new_has_async_data(unsigned long group_tag, char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(1543, g_tag_file_new_globals.backend);
    bool found = false;
    if (g_tag_file_new_globals.backend->asynchronous_read_interface)
    {
        s_tag_group const * group = tag_group_get(group_tag);
        found = g_tag_file_new_globals.backend->asynchronous_read_interface->has_async_data(group, name);
    }
    return found;
}

void tag_files_new_predict_load(c_tag_files_prediction_manager * prediction_manager, unsigned long group_tag, char const * name)
{
    assert_tag_debug_untracked_jul_11_2011(1593, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->prefetch_backend)
    {
        c_tag_group_files_prefetch_tag_read_context read_context(g_tag_file_new_allocator);
        g_tag_file_new_globals.backend->prefetch_backend->predict_tag_load(prediction_manager, &read_context, tag_group_get(group_tag), name);
    }
}

c_tag_group_files_prefetch_tag_read_context::c_tag_group_files_prefetch_tag_read_context(c_allocation_interface * allocator) :
    m_allocator(allocator)
{
}

bool c_tag_group_files_prefetch_tag_read_context::acquire_tag_read_context(s_tag_group const * group, char const * name, s_tag_read_parameters * out_read_parameters)
{
    out_read_parameters->editor_manager = &m_field_editor_manager;
    out_read_parameters->runtime_platform = get_runtime_platform_type();
    out_read_parameters->scratch_allocator = m_allocator;
    out_read_parameters->tag_allocator = m_allocator_storage.construct(group, m_allocator);
    return true;
}

void c_tag_group_files_prefetch_tag_read_context::release_tag_read_context(s_tag_read_parameters * in_out_read_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(1575, in_out_read_parameters->tag_allocator==m_allocator_storage.get());
    m_allocator_storage.destruct();
    in_out_read_parameters->tag_allocator = NULL;
}

void tag_files_new_predict_load_from_block(c_tag_files_prediction_manager * prediction_manager, s_tag_block const * block)
{
    assert_tag_debug_untracked_jul_11_2011(1608, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->prefetch_backend)
    {
        c_tag_group_files_prefetch_tag_read_context read_context(g_tag_file_new_allocator);
        g_tag_file_new_globals.backend->prefetch_backend->predict_tag_load_from_block(prediction_manager, &read_context, block);
    }
}

void tag_files_new_predict_load_finished(void)
{
    assert_tag_debug_untracked_jul_11_2011(1622, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->prefetch_backend)
    {
        g_tag_file_new_globals.backend->prefetch_backend->finished_predict_tag_load();
    }
}

void tag_files_new_sync_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(1635, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->xsync_backend)
    {
        g_tag_file_new_globals.backend->xsync_backend->initialize();
    }
}

void tag_files_new_sync_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(1648, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->xsync_backend)
    {
        g_tag_file_new_globals.backend->xsync_backend->dispose();
    }
}

void tag_files_new_sync_idle(void)
{
    assert_tag_debug_untracked_jul_11_2011(1661, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->xsync_backend)
    {
        g_tag_file_new_globals.backend->xsync_backend->on_idle();
    }
}

bool tag_files_new_sync_tags_changed(void)
{
    assert_tag_debug_untracked_jul_11_2011(1674, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->xsync_backend)
    {
        result = g_tag_file_new_globals.backend->xsync_backend->tags_changed();
    }
    return result;
}

c_tag_file_difference_iterator * tag_files_new_sync_get_difference_iterator(void)
{
    assert_tag_debug_untracked_jul_11_2011(1689, g_tag_file_new_globals.backend);
    c_tag_file_difference_iterator * result = NULL;
    if (g_tag_file_new_globals.backend->xsync_backend)
    {
        result = g_tag_file_new_globals.backend->xsync_backend->get_difference_iterator();
    }
    return result;
}

void tag_files_new_sync_dispose_difference_iterator(c_tag_file_difference_iterator * iterator)
{
    assert_tag_debug_untracked_jul_11_2011(1703, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->xsync_backend)
    {
        g_tag_file_new_globals.backend->xsync_backend->dispose_difference_iterator(iterator);
    }
}

void tag_files_new_sync_reload_begin(void)
{
    assert_tag_debug_untracked_jul_11_2011(1716, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->xsync_backend)
    {
        g_tag_file_new_globals.backend->xsync_backend->reload_begin();
    }
}

void tag_files_new_sync_reload_end(void)
{
    assert_tag_debug_untracked_jul_11_2011(1729, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->xsync_backend)
    {
        g_tag_file_new_globals.backend->xsync_backend->reload_end();
    }
}

void * tag_group_files_build_index(void * old_index, char const * group_filter, char const * name_filter, c_tag_group_dictionary * dictionary, c_allocation_interface * allocator)
{
    assert_tag_debug_untracked_jul_11_2011(1746, g_tag_file_new_globals.backend);
    void * result = NULL;
    if (g_tag_file_new_globals.backend->index_backend)
    {
        result = g_tag_file_new_globals.backend->index_backend->build_complete_tag_file_index(old_index, group_filter, name_filter, dictionary, allocator, false);
    }
    return result;
}

void const * tag_group_files_try_to_get_master_tag_file_index_DONT_CACHE_DONT_MODIFY(void)
{
    assert_tag_debug_untracked_jul_11_2011(1760, g_tag_file_new_globals.backend);
    void const * result = NULL;
    if (g_tag_file_new_globals.backend->index_backend)
    {
        result = g_tag_file_new_globals.backend->index_backend->try_to_get_master_tag_file_index_DONT_CACHE_DONT_MODIFY();
    }
    return result;
}

void tag_files_new_set_cache_file_output(c_allocation_interface * allocator, c_cache_file_builder_tag_resource_output * resource_output)
{
    assert_tag_debug_untracked_jul_11_2011(1775, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->cache_builder_backend)
    {
        g_tag_file_new_globals.backend->cache_builder_backend->set_cache_file_output(allocator, resource_output);
    }
}

void tag_files_new_close_cache_file_output(void)
{
    assert_tag_debug_untracked_jul_11_2011(1788, g_tag_file_new_globals.backend);
    if (g_tag_file_new_globals.backend->cache_builder_backend)
    {
        g_tag_file_new_globals.backend->cache_builder_backend->close_cache_file_output();
    }
}

bool tag_load_from_backend_new(s_tag_block * out_block, s_tag_group const * group, char const * name, c_load_tag_flag flags, e_tag_file_open_result * out_open_result, bool * out_read_only, unsigned long * out_checksum, c_tag_alternate_stream_consumer * stream_consumer)
{
    assert_tag_debug_untracked_jul_11_2011(2056, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->instance_read_backend)
    {
        c_tag_group_files_allocator allocator(group, g_tag_file_new_allocator);
        c_tag_field_editor_manager_default editor_manager;
        s_tag_read_parameters read_parameters;
        read_parameters.scratch_allocator = g_tag_file_new_allocator;
        read_parameters.tag_allocator = &allocator;
        read_parameters.editor_manager = &editor_manager;
        read_parameters.runtime_platform = get_runtime_platform_type();
        result = g_tag_file_new_globals.backend->instance_read_backend->read_tag_instance(
            &read_parameters,
            flags.test(_load_tag_unknown0_bit),
            out_open_result,
            out_read_only,
            out_checksum,
            group,
            name,
            out_block,
            stream_consumer);
    }
    if (!result && g_tag_file_new_globals.backend->read_backend)
    {
        c_tag_group_files_allocator allocator(group, g_tag_file_new_allocator);
        c_tag_field_editor_manager_default editor_manager;
        s_tag_read_parameters read_parameters;
        read_parameters.scratch_allocator = g_tag_file_new_allocator;
        read_parameters.tag_allocator = &allocator;
        read_parameters.editor_manager = &editor_manager;
        read_parameters.runtime_platform = get_runtime_platform_type();
        result = tag_load_new_from_backend(
            &read_parameters,
            g_tag_file_new_globals.backend->read_backend,
            g_tag_file_new_globals.backend->resource_backend,
            flags.test(_load_tag_unknown0_bit),
            out_open_result,
            out_read_only,
            out_checksum,
            group,
            name,
            out_block,
            stream_consumer);
    }
    return result;
}

c_tag_group_files_allocator::c_tag_group_files_allocator(s_tag_group const * tag_group, c_allocation_interface * allocation) :
    m_tag_group(tag_group),
    m_allocation(allocation)
{
    assert_tag_debug_untracked_jul_11_2011(139, m_tag_group);
}

long c_tag_group_files_allocator::string_id_new(char const * string)
{
    return ::string_id_new(string);
}

char const * c_tag_group_files_allocator::string_id_get_string_const(long string_id)
{
    return ::string_id_get_string_const(string_id);
}

void c_tag_group_files_allocator::string_id_release(long string_id)
{
}

char const * c_tag_group_files_allocator::add_tracked_string(char const * string)
{
    return tag_name_new(string);
}

void c_tag_group_files_allocator::remove_tracked_string(char const * string)
{
    tag_name_free(string);
}

void * c_tag_group_files_allocator::allocate(long size, long alignment_bits, char const * type, unsigned long flags)
{
    return tag_memory_realloc(NULL, size, alignment_bits, m_tag_group->name, type, flags);
}

void c_tag_group_files_allocator::deallocate(void * pointer, long alignment_bits, unsigned long flags)
{
    tag_memory_realloc(pointer, 0, alignment_bits, m_tag_group->name, NULL, flags);
}

void * c_tag_group_files_allocator::allocate_temporary(long size, long alignment_bits, char const * type)
{
    return m_allocation->allocate(size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 197, "tag temporary storage", NULL, type);
}

void c_tag_group_files_allocator::deallocate_temporary(void * pointer, long alignment_bits)
{
    m_allocation->deallocate(pointer, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 204);
}

bool tag_save_to_backend_new(s_tag_group const * group, char const * name, s_tag_block * block, unsigned long * out_checksum, c_tag_alternate_stream_iterator * stream_iterator)
{
    assert_tag_debug_untracked_jul_11_2011(2158, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->create_backend)
    {
        c_tag_group_files_allocator allocator(group, g_tag_file_new_allocator);
        c_tag_field_editor_manager_default editor_manager;
        c_tag_resource_persist_writer * persist_writer = g_tag_file_new_globals.backend->resource_backend ? g_tag_file_new_globals.backend->resource_backend->get_persist_writer() : NULL;
        s_tag_persist_parameters persist_parameters;
        persist_parameters.scratch_allocator = g_tag_file_new_allocator;
        persist_parameters.tag_allocator = &allocator;
        persist_parameters.editor_manager = &editor_manager;
        persist_parameters.runtime_platform = get_runtime_platform_type();
        persist_parameters.resource_reader = NULL;
        persist_parameters.resource_writer = persist_writer;
        result = tag_save_new(&persist_parameters, g_tag_file_new_globals.backend->create_backend, group, name, false, block, out_checksum, stream_iterator);
    }
    return result;
}

bool tag_files_new_backend_supports_alternate_streams(void)
{
    return true;
}

bool tag_files_new_can_load_tags(void)
{
    assert_tag_debug_untracked_jul_11_2011(2192, g_tag_file_new_globals.backend);
    bool result = false;
    if (g_tag_file_new_globals.backend->read_backend)
    {
        result = g_tag_file_new_globals.backend->read_backend->can_load_tags();
    }
    return result;
}

long c_monolithic_tag_group_files_allocator::string_id_new(char const * string)
{
    return ::string_id_new(string);
}

char const * c_monolithic_tag_group_files_allocator::string_id_get_string_const(long string_id)
{
    return ::string_id_get_string_const(string_id);
}

void c_monolithic_tag_group_files_allocator::string_id_release(long string_id)
{
}

char const * c_monolithic_tag_group_files_allocator::add_tracked_string(char const * string)
{
    return tag_name_new(string);
}

void c_monolithic_tag_group_files_allocator::remove_tracked_string(char const * string)
{
    tag_name_free(string);
}

void * c_monolithic_tag_group_files_allocator::allocate(long size, long alignment_bits, char const * type, unsigned long flags)
{
    return tag_memory_realloc(NULL, size, alignment_bits, NULL, type, flags);
}

void c_monolithic_tag_group_files_allocator::deallocate(void * pointer, long alignment_bits, unsigned long flags)
{
    tag_memory_realloc(pointer, 0, alignment_bits, NULL, NULL, flags);
}

void * c_monolithic_tag_group_files_allocator::allocate_temporary(long size, long alignment_bits, char const * type)
{
    return tag_memory_realloc(NULL, size, alignment_bits, "temporary", type, 0);
}

void c_monolithic_tag_group_files_allocator::deallocate_temporary(void * pointer, long alignment_bits)
{
    tag_memory_free(pointer, alignment_bits);
}

/* ---------- private code */
