/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include "omaha\saved_games\game_state_xenon.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\cache\optional_cache.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\cseries\async_io_windows.h"
#include "omaha\cseries\async_spasm.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\damaged_media.h"
#include "omaha\main\main.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\game_state.h"
#include "omaha\saved_games\game_state_procs.h"
#include "omaha\scenario\scenario.h"
#include "omaha\shell\shell_xenon.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\game_state_xenon.cpp"

#define advance_void_pointer(pointer, offset) offset_pointer((pointer), (offset))

/* ---------- prototypes */

static void game_state_yield_until_done(void);
static void game_state_idle_save_game_block(void const * buffer);
static e_async_completion game_state_write_signature_callback(void * context);
static void game_state_terminate_save_game_block(void const * buffer);
static void game_state_initialize_file_storage(void);
static void game_state_initialize_memory_storage(void);
static void game_state_dispose_file_storage(void);
static void game_state_dispose_memory_storage(void);
static void game_state_write_to_file_storage(long storage_index);
static void game_state_write_to_memory_storage(long storage_index);
static bool game_state_file_storage_is_valid(long storage_index);
static bool game_state_memory_storage_is_valid(long storage_index);
static bool game_state_read_from_file_storage(long storage_index, long game_state_proc_flags);
static bool game_state_read_header_from_file_storage(long storage_index, s_game_state_header * header);
static void game_state_dereference_and_initialize_runtime_manifest(void);
static bool game_state_read_from_memory_storage(long storage_index, long game_state_proc_flags);
static bool game_state_read_header_from_memory_storage(long storage_index, s_game_state_header * header);

/* ---------- globals */

static s_xenon_game_state_globals xenon_game_state_globals;
c_game_state_xenon_optional_cache_saving_callback g_game_state_xenon_optional_cache_saving_callback;
c_game_state_xenon_optional_cache_loading_callback g_game_state_xenon_optional_cache_loading_callback;

/* ---------- public code */

void * game_state_allocate_buffer(long cpu_size, long persist_size, long * out_guard_page_size)
{
    assert_tag_debug_untracked_jul_11_2011(281, !xenon_game_state_globals.allocated);
    assert_tag_debug_untracked_jul_11_2011(283, cpu_size>0);
    assert_tag_debug_untracked_jul_11_2011(284, persist_size<= cpu_size);
    assert_tag_debug_untracked_jul_11_2011(286, out_guard_page_size);

    *out_guard_page_size = 0;

    vassert_tag_debug_untracked_jul_11_2011(290, !(static_cast<unsigned long>(cpu_size) & k_physical_memory_page_mask), "!(cpu_size&k_physical_memory_page_mask)");

    long allocation_size = cpu_size;
    void * allocation = _physical_memory_malloc(
        _memory_stage_game_initialize,
        "game state",
        allocation_size,
        0,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        294);
    void * buffer = allocation;

    xenon_game_state_globals.allocated = true;
    xenon_game_state_globals.allocation = allocation;
    xenon_game_state_globals.allocation_size = allocation_size;
    xenon_game_state_globals.buffer = buffer;
    xenon_game_state_globals.buffer_size = cpu_size;
    xenon_game_state_globals.buffer_size_to_persist = persist_size;

    return buffer;
}

void game_state_set_buffer_protection(void * buffer, long cpu_size, long guard_page_size)
{
    assert_tag_debug_untracked_jul_11_2011(336, buffer>=xenon_game_state_globals.allocation && advance_void_pointer(buffer, cpu_size+guard_page_size)<=advance_void_pointer(xenon_game_state_globals.allocation, xenon_game_state_globals.allocation_size));
    physical_memory_make_range_writeable(xenon_game_state_globals.allocation, xenon_game_state_globals.allocation_size);
}

void game_state_free_buffer(void)
{
    assert_tag_debug_untracked_jul_11_2011(366, xenon_game_state_globals.allocated);

    if (xenon_game_state_globals.allocation != NULL)
    {
        physical_memory_free(xenon_game_state_globals.allocation);
    }

    xenon_game_state_globals.allocation = NULL;
    xenon_game_state_globals.allocation_size = 0;
    xenon_game_state_globals.buffer = NULL;
    xenon_game_state_globals.buffer_size = 0;
    xenon_game_state_globals.allocated = false;
}

void * game_state_allocate_temporary_buffer(long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(385, xenon_game_state_globals.allocated);
    assert_tag_debug_untracked_jul_11_2011(386, xenon_game_state_globals.temporary_buffer==NULL);
    assert_tag_debug_untracked_jul_11_2011(387, buffer_size==xenon_game_state_globals.buffer_size_to_persist);

    xenon_game_state_globals.temporary_buffer = _optional_cache_try_to_allocate(
        _optional_cache_user_game_state_loading,
        _optional_cache_user_cant_fail_blocking,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        393,
        xenon_game_state_globals.buffer_size_to_persist,
        &g_game_state_xenon_optional_cache_loading_callback);
    scenario_do_resource_fixup_for_havok();

    return xenon_game_state_globals.temporary_buffer;
}

void game_state_free_temporary_buffer(void * buffer, long buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(405, buffer==xenon_game_state_globals.temporary_buffer && buffer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(406, buffer_size==xenon_game_state_globals.buffer_size_to_persist);

    _optional_cache_free(
        _optional_cache_user_game_state_loading,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        408,
        xenon_game_state_globals.temporary_buffer);
    xenon_game_state_globals.temporary_buffer = NULL;
}

void game_state_initialize_storage(void)
{
    assert_tag_debug_untracked_jul_11_2011(417, xenon_game_state_globals.allocated);

    if (shell_has_utility_drive())
    {
        xenon_game_state_globals.storage_type = _game_state_storage_file;
    }
    else
    {
        xenon_game_state_globals.storage_type = _game_state_storage_memory;
    }

    switch (xenon_game_state_globals.storage_type)
    {
        case _game_state_storage_file:
            game_state_initialize_file_storage();
            break;

        case _game_state_storage_memory:
            game_state_initialize_memory_storage();
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(438, "unreachable");
            break;
    }

    optional_cache_register_user(_optional_cache_user_game_state_saving, &g_game_state_xenon_optional_cache_saving_callback);
    optional_cache_register_user(_optional_cache_user_game_state_loading, &g_game_state_xenon_optional_cache_loading_callback);
}

void game_state_dispose_storage(void)
{
    optional_cache_unregister_user(_optional_cache_user_game_state_saving, &g_game_state_xenon_optional_cache_saving_callback);
    optional_cache_unregister_user(_optional_cache_user_game_state_loading, &g_game_state_xenon_optional_cache_loading_callback);

    switch (xenon_game_state_globals.storage_type)
    {
        case _game_state_storage_file:
            game_state_dispose_file_storage();
            break;

        case _game_state_storage_memory:
            game_state_dispose_memory_storage();
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(463, "unreachable");
            break;
    }
}

void game_state_allocate_guard_page(void * buffer, long cpu_size, long guard_page_size, long * cpu_allocation_size)
{
}

long game_state_get_file_references(long maximum_count, s_file_reference * out_references)
{
    long count = 0;
    return count;
}

void game_state_storage_initialize_for_new_map(void)
{
    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(612, xenon_game_state_globals.working_file_identifier == NONE);

    switch (xenon_game_state_globals.storage_type)
    {
        case _game_state_storage_file:
            if (main_game_reset_in_progress())
            {
                game_state_dereference_and_initialize_runtime_manifest();
            }
            else
            {
                xenon_game_state_globals.runtime_manifest.initialize();
                xenon_game_state_globals.file_manager.clear();
            }
            break;

        case _game_state_storage_memory:
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(637, "unreachable");
            break;
    }
}

void s_game_state_file_storage_manfiest::initialize(void)
{
    memset(this, 0, sizeof(*this));
    file_identifiers.set_all(NONE);
}

long game_state_get_storage_count(void)
{
    long storage_count = 0;

    switch (xenon_game_state_globals.storage_type)
    {
        case _game_state_storage_file:
            storage_count = k_saved_game_storage_max_count;
            break;

        case _game_state_storage_memory:
            storage_count = 1;
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(658, "unreachable");
            break;
    }

    return storage_count;
}

void game_state_write_to_storage(long storage_index)
{
    assert_tag_debug_untracked_jul_11_2011(668, VALID_INDEX(storage_index, game_state_get_storage_count()));

    switch (xenon_game_state_globals.storage_type)
    {
        case _game_state_storage_file:
            game_state_write_to_file_storage(storage_index);
            break;

        case _game_state_storage_memory:
            game_state_write_to_memory_storage(storage_index);
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(679, "unreachable");
            break;
    }
}

bool game_state_storage_is_valid(long storage_index)
{
    bool is_valid = false;
    assert_tag_debug_untracked_jul_11_2011(691, VALID_INDEX(storage_index, game_state_get_storage_count()));

    switch (xenon_game_state_globals.storage_type)
    {
        case _game_state_storage_file:
            is_valid = game_state_file_storage_is_valid(storage_index);
            break;

        case _game_state_storage_memory:
            is_valid = game_state_memory_storage_is_valid(storage_index);
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(702, "unreachable");
            break;
    }

    return is_valid;
}

bool game_state_read_from_storage(long storage_index, long game_state_proc_flags)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(715, VALID_INDEX(storage_index, game_state_get_storage_count()));

    switch (xenon_game_state_globals.storage_type)
    {
        case _game_state_storage_file:
            success = game_state_read_from_file_storage(storage_index, game_state_proc_flags);
            break;

        case _game_state_storage_memory:
            success = game_state_read_from_memory_storage(storage_index, game_state_proc_flags);
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(726, "unreachable");
            break;
    }

    return success;
}

bool game_state_read_header_from_storage(long storage_index, s_game_state_header * header)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(739, VALID_INDEX(storage_index, game_state_get_storage_count()));

    switch (xenon_game_state_globals.storage_type)
    {
        case _game_state_storage_file:
            success = game_state_read_header_from_file_storage(storage_index, header);
            break;

        case _game_state_storage_memory:
            success = game_state_read_header_from_memory_storage(storage_index, header);
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(750, "unreachable");
            break;
    }

    return success;
}

bool game_state_persistent_storage_exists(e_controller_index controller_index)
{
    bool exists = false;
    return exists;
}

void game_state_file_storage_get_state_for_film_clip(s_game_state_file_storage_manfiest * out_manifest)
{
    out_manifest->initialize();
    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(772, xenon_game_state_globals.working_file_identifier == NONE);

    if (xenon_game_state_globals.storage_type == _game_state_storage_file)
    {
        *out_manifest = xenon_game_state_globals.runtime_manifest;
        xenon_game_state_globals.file_manager.validate();
    }
}

void game_state_file_storage_set_state_for_film_clip(s_game_state_file_storage_manfiest const * manifest)
{
    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(789, xenon_game_state_globals.working_file_identifier == NONE);

    if (xenon_game_state_globals.storage_type == _game_state_storage_file)
    {
        assert_tag_debug_untracked_jul_11_2011(793, xenon_game_state_globals.file_manager.initialized());
        xenon_game_state_globals.file_manager.validate();
        game_state_dereference_and_initialize_runtime_manifest();
        assert_tag_debug_untracked_jul_11_2011(802, xenon_game_state_globals.file_manager.get_referenced_count_by_type( c_game_state_xenon_storage_file_manager::_reference_film) == 0);

        long slot_count = manifest->file_identifiers.get_count();
        for (long slot_index = 0; slot_index < slot_count; slot_index++)
        {
            long identifier = manifest->file_identifiers[slot_index];
            if (identifier != NONE)
            {
                xenon_game_state_globals.file_manager.verify_identifier(identifier);
                xenon_game_state_globals.file_manager.increment_refrence(c_game_state_xenon_storage_file_manager::_reference_game, slot_index, identifier);
                xenon_game_state_globals.file_manager.set_valid_for_read(identifier, true);
            }
        }

        xenon_game_state_globals.runtime_manifest = *manifest;
        xenon_game_state_globals.file_manager.validate();
    }
}

void game_state_file_storage_notify_film_checkpoint_allocated(long checkpoint_index, s_game_state_file_storage_manfiest * out_manifest)
{
    out_manifest->initialize();
    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(847, xenon_game_state_globals.working_file_identifier == NONE);

    if (xenon_game_state_globals.storage_type == _game_state_storage_file)
    {
        long slot_count = xenon_game_state_globals.runtime_manifest.file_identifiers.get_count();
        assert_tag_debug_untracked_jul_11_2011(853, xenon_game_state_globals.file_manager.initialized());
        xenon_game_state_globals.file_manager.validate();

        for (long slot_index = 0; slot_index < slot_count; slot_index++)
        {
            long identifier = xenon_game_state_globals.runtime_manifest.file_identifiers[slot_index];
            if (identifier != NONE)
            {
                xenon_game_state_globals.file_manager.increment_refrence(c_game_state_xenon_storage_file_manager::_reference_film, checkpoint_index, identifier);
            }
        }

        *out_manifest = xenon_game_state_globals.runtime_manifest;
        xenon_game_state_globals.file_manager.validate();
    }
}

void game_state_file_storage_notify_film_checkpoint_released(long checkpoint_index, s_game_state_file_storage_manfiest const * manifest)
{
    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(885, xenon_game_state_globals.working_file_identifier == NONE);

    if (xenon_game_state_globals.storage_type == _game_state_storage_file)
    {
        long slot_count = manifest->file_identifiers.get_count();
        assert_tag_debug_untracked_jul_11_2011(891, xenon_game_state_globals.file_manager.initialized());
        xenon_game_state_globals.file_manager.validate();

        for (long slot_index = 0; slot_index < slot_count; slot_index++)
        {
            long identifier = manifest->file_identifiers[slot_index];
            if (identifier != NONE)
            {
                xenon_game_state_globals.file_manager.decrement_refrence(c_game_state_xenon_storage_file_manager::_reference_film, checkpoint_index, identifier);
            }
        }

        xenon_game_state_globals.file_manager.validate();
    }
}

void game_state_file_storage_notify_film_checkpoint_reverted(long checkpoint_index, s_game_state_file_storage_manfiest const * manifest)
{
    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(921, xenon_game_state_globals.working_file_identifier == NONE);

    if (xenon_game_state_globals.storage_type == _game_state_storage_file)
    {
        assert_tag_debug_untracked_jul_11_2011(925, xenon_game_state_globals.file_manager.initialized());
        xenon_game_state_globals.file_manager.validate();
        game_state_dereference_and_initialize_runtime_manifest();

        long slot_count = manifest->file_identifiers.get_count();
        assert_tag_debug_untracked_jul_11_2011(937, xenon_game_state_globals.file_manager.initialized());

        for (long slot_index = 0; slot_index < slot_count; slot_index++)
        {
            long identifier = manifest->file_identifiers[slot_index];
            if (identifier != NONE)
            {
                xenon_game_state_globals.file_manager.verify_identifier(identifier);
                assert_tag_debug_untracked_jul_11_2011(952, xenon_game_state_globals.file_manager.get_referenced_by_type( c_game_state_xenon_storage_file_manager::_reference_film, identifier));
                xenon_game_state_globals.file_manager.increment_refrence(c_game_state_xenon_storage_file_manager::_reference_game, slot_index, identifier);
            }
        }

        xenon_game_state_globals.runtime_manifest = *manifest;
        xenon_game_state_globals.file_manager.validate();
    }
}

bool game_state_file_storage_get_file_handle(long identifier, s_file_handle * out_handle)
{
    bool success = false;
    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(981, xenon_game_state_globals.working_file_identifier == NONE);

    if (xenon_game_state_globals.storage_type == _game_state_storage_file)
    {
        assert_tag_debug_untracked_jul_11_2011(985, xenon_game_state_globals.file_manager.initialized());
        xenon_game_state_globals.file_manager.validate();
        *out_handle = xenon_game_state_globals.file_manager.get_file_handle_allow_unreferenced(identifier);
        success = true;
    }

    return success;
}

char const * c_game_state_xenon_optional_cache_saving_callback::get_name(void)
{
    return "game_state_saving";
}

void c_game_state_xenon_optional_cache_saving_callback::get_memory_configuration(
    e_map_memory_configuration memory_configuration,
    s_optional_cache_user_memory_configuration * out_configuration)
{
    if (map_memory_configuration_is_campaign(memory_configuration))
    {
        assert_tag_debug_untracked_jul_11_2011(1013, xenon_game_state_globals.buffer_size_to_persist!=0);
        out_configuration->maximum_priority = _optional_cache_user_cant_fail_blocking;
        out_configuration->maximum_size = xenon_game_state_globals.buffer_size_to_persist;
    }
    else
    {
        out_configuration->maximum_priority = _optional_cache_user_can_fail;
        out_configuration->maximum_size = 0;
    }
}

void c_game_state_xenon_optional_cache_saving_callback::idle(void const * buffer)
{
    game_state_idle_save_game_block(buffer);
}

void c_game_state_xenon_optional_cache_saving_callback::terminate(void const * buffer)
{
    game_state_terminate_save_game_block(buffer);
}

char const * c_game_state_xenon_optional_cache_loading_callback::get_name(void)
{
    return "game_state_loading";
}

void c_game_state_xenon_optional_cache_loading_callback::get_memory_configuration(
    e_map_memory_configuration memory_configuration,
    s_optional_cache_user_memory_configuration * out_configuration)
{
    if (map_memory_configuration_is_campaign(memory_configuration) || map_memory_configuration_is_saved_film(memory_configuration))
    {
        assert_tag_debug_untracked_jul_11_2011(1056, xenon_game_state_globals.buffer_size_to_persist!=0);
        out_configuration->maximum_priority = _optional_cache_user_cant_fail_blocking;
        out_configuration->maximum_size = xenon_game_state_globals.buffer_size_to_persist;
    }
    else
    {
        out_configuration->maximum_priority = _optional_cache_user_can_fail;
        out_configuration->maximum_size = 0;
    }
}

void c_game_state_xenon_optional_cache_loading_callback::idle(void const * buffer)
{
    halt_tag_debug_untracked_jul_11_2011(1072, "game state loading block was not released");
}

void c_game_state_xenon_optional_cache_loading_callback::terminate(void const * buffer)
{
    halt_tag_debug_untracked_jul_11_2011(1079, "game state loading block was not released");
}

/* ---------- private code */

static void game_state_yield_until_done(void)
{
    if (xenon_game_state_globals.async_buffer != NULL)
    {
        game_state_terminate_save_game_block(xenon_game_state_globals.async_buffer);
    }

    assert_tag_debug_untracked_jul_11_2011(1090, xenon_game_state_globals.async_buffer_life_cycle==_game_state_buffer_life_cycle_idle);
    assert_tag_debug_untracked_jul_11_2011(1091, xenon_game_state_globals.async_buffer==NULL);
}

static e_async_completion game_state_write_signature_callback(void * context)
{
    assert_tag_debug_untracked_jul_11_2011(1099, xenon_game_state_globals.async_buffer!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1100, xenon_game_state_globals.async_buffer_life_cycle==_game_state_buffer_life_cycle_signing);

    game_state_security_write_signature(false, xenon_game_state_globals.async_buffer);
    xenon_game_state_globals.signing_complete.set(1);

    return _async_completion_retry;
}

static void game_state_idle_save_game_block(void const * buffer)
{
    bool finished = false;
    assert_tag_debug_untracked_jul_11_2011(1113, buffer!=NULL && buffer==xenon_game_state_globals.async_buffer);

    switch (xenon_game_state_globals.async_buffer_life_cycle)
    {
        case _game_state_buffer_life_cycle_ready_to_sign:
            {
                s_game_state_signature_task task;
                memset(&task, 0, sizeof(task));
                xenon_game_state_globals.async_buffer_life_cycle = _game_state_buffer_life_cycle_signing;
                xenon_game_state_globals.signing_complete.set(0);
                assert_tag_debug_untracked_jul_11_2011(1126, !async_task_id_is_valid(xenon_game_state_globals.game_state_signing_task));
                xenon_game_state_globals.game_state_signing_task.m_id = async_task_add<s_game_state_signature_task>(
                    k_game_state_async_category_signature,
                    &task,
                    k_game_state_async_priority,
                    game_state_write_signature_callback,
                    &xenon_game_state_globals.signing_complete).m_id;
                if (async_task_id_is_valid(xenon_game_state_globals.game_state_signing_task))
                {
                    // Signing is in progress. Poll it on the next idle callback.
                }
                else
                {
                    generate_event(_event_error, "game_state: failed to allocate async task for signing");
                    finished = true;
                }
            }
            break;

        case _game_state_buffer_life_cycle_signing:
            if (xenon_game_state_globals.signing_complete == 0)
            {
                break;
            }
            else
            {
                xenon_game_state_globals.game_state_signing_task.m_id = k_invalid_async_task_id.m_id;
                async_write_position(
                    xenon_game_state_globals.file_manager.get_file_handle(xenon_game_state_globals.working_file_identifier),
                    xenon_game_state_globals.async_buffer,
                    xenon_game_state_globals.buffer_size_to_persist,
                    0,
                    k_game_state_async_priority,
                    k_game_state_async_category_signature,
                    true,
                    &xenon_game_state_globals.bytes_written,
                    &xenon_game_state_globals.writing_complete);
                xenon_game_state_globals.async_buffer_life_cycle = _game_state_buffer_life_cycle_writing;
            }

        case _game_state_buffer_life_cycle_writing:
            if (xenon_game_state_globals.writing_complete != 0)
            {
                xenon_game_state_globals.file_manager.set_valid_for_read(
                    xenon_game_state_globals.working_file_identifier,
                    xenon_game_state_globals.bytes_written == xenon_game_state_globals.buffer_size_to_persist);
                if (!xenon_game_state_globals.file_manager.get_valid_for_read(xenon_game_state_globals.working_file_identifier))
                {
                    generate_event(_event_error, "saved game state file became invalid for reading during asynchronous game_state_write_to_file()");
                }
                finished = true;
            }
            break;

        default:
            generate_event(_event_error, "game_state: stolen buffer in invalid life cycle #%d, aborting", xenon_game_state_globals.async_buffer_life_cycle);
            finished = true;
            break;
    }

    if (finished)
    {
        assert_tag_debug_untracked_jul_11_2011(1194, !async_task_id_is_valid(xenon_game_state_globals.game_state_signing_task));
        _optional_cache_free(
            _optional_cache_user_game_state_saving,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            1196,
            xenon_game_state_globals.async_buffer);
        xenon_game_state_globals.working_file_identifier = NONE;
        xenon_game_state_globals.async_buffer = NULL;
        xenon_game_state_globals.async_buffer_life_cycle = _game_state_buffer_life_cycle_idle;
    }
}

static void game_state_terminate_save_game_block(void const * buffer)
{
    while (xenon_game_state_globals.async_buffer != NULL)
    {
        game_state_idle_save_game_block(buffer);
        if (xenon_game_state_globals.async_buffer != NULL)
        {
            SwitchToThread();
        }
    }
}

static void game_state_initialize_file_storage(void)
{
    assert_tag_debug_untracked_jul_11_2011(1224, !xenon_game_state_globals.file_manager.initialized());
    xenon_game_state_globals.working_file_identifier = NONE;
    xenon_game_state_globals.runtime_manifest.initialize();
    xenon_game_state_globals.file_manager.initialize();
}

static void game_state_initialize_memory_storage(void)
{
    long storage_buffer_size = k_game_state_file_size;
    assert_tag_debug_untracked_jul_11_2011(1238, !xenon_game_state_globals.game_state_storage_buffer);
    xenon_game_state_globals.game_state_storage_buffer = _physical_memory_malloc(
        _memory_stage_game_initialize,
        "game state storage",
        storage_buffer_size,
        0,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        1239);
    vassert_tag_debug_untracked_jul_11_2011(1242, xenon_game_state_globals.game_state_storage_buffer != NULL, "failed to allocate buffer for no-hd game state");
    xenon_game_state_globals.working_file_identifier = NONE;
}

static void game_state_dispose_file_storage(void)
{
    assert_tag_debug_untracked_jul_11_2011(1253, xenon_game_state_globals.file_manager.initialized());
    xenon_game_state_globals.file_manager.dispose();
}

static void game_state_dispose_memory_storage(void)
{
    if (xenon_game_state_globals.game_state_storage_buffer != NULL)
    {
        physical_memory_free(xenon_game_state_globals.game_state_storage_buffer);
        xenon_game_state_globals.game_state_storage_buffer = NULL;
    }
}

static void game_state_write_to_file_storage(long storage_index)
{
    assert_tag_debug_untracked_jul_11_2011(1274, xenon_game_state_globals.allocated);
    assert_tag_debug_untracked_jul_11_2011(1275, xenon_game_state_globals.file_manager.initialized());
    assert_tag_debug_untracked_jul_11_2011(1277, game_state_proc_globals_get_state()==_game_state_proc_state_saving);

    game_state_yield_until_done();

    assert_tag_debug_untracked_jul_11_2011(1281, xenon_game_state_globals.async_buffer_life_cycle==_game_state_buffer_life_cycle_idle);
    assert_tag_debug_untracked_jul_11_2011(1282, xenon_game_state_globals.async_buffer==NULL);

    xenon_game_state_globals.file_manager.validate();

    if (xenon_game_state_globals.runtime_manifest.file_identifiers[storage_index] != NONE)
    {
        xenon_game_state_globals.file_manager.decrement_refrence(
            c_game_state_xenon_storage_file_manager::_reference_game,
            storage_index,
            xenon_game_state_globals.runtime_manifest.file_identifiers[storage_index]);
    }

    assert_tag_debug_untracked_jul_11_2011(1299, xenon_game_state_globals.working_file_identifier == NONE);

    xenon_game_state_globals.working_file_identifier = xenon_game_state_globals.file_manager.allocate_file_storage(storage_index);
    xenon_game_state_globals.runtime_manifest.file_identifiers[storage_index] = xenon_game_state_globals.working_file_identifier;
    xenon_game_state_globals.file_manager.validate();

    xenon_game_state_globals.async_buffer = _optional_cache_try_to_allocate(
        _optional_cache_user_game_state_saving,
        _optional_cache_user_cant_fail_blocking,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        1317,
        xenon_game_state_globals.buffer_size_to_persist,
        &g_game_state_xenon_optional_cache_saving_callback);

    if (xenon_game_state_globals.async_buffer != NULL)
    {
        xenon_game_state_globals.async_buffer_life_cycle = _game_state_buffer_life_cycle_allocated;
        xenon_game_state_globals.game_state_signing_task.m_id = k_invalid_async_task_id.m_id;
        xenon_game_state_globals.signing_complete.set(0);
        xenon_game_state_globals.writing_complete.set(0);
        xenon_game_state_globals.bytes_written.set(0);
        memcpy(xenon_game_state_globals.async_buffer, xenon_game_state_globals.buffer, xenon_game_state_globals.buffer_size_to_persist);
        xenon_game_state_globals.async_buffer_life_cycle = _game_state_buffer_life_cycle_ready_to_sign;
        game_state_idle_save_game_block(xenon_game_state_globals.async_buffer);
    }
    else
    {
        game_state_security_write_signature(false, NULL);
        {
            c_async_completion_flag completion_flag;
            c_synchronized_int32 bytes_written;
            async_write_position(
                xenon_game_state_globals.file_manager.get_file_handle(xenon_game_state_globals.working_file_identifier),
                xenon_game_state_globals.buffer,
                xenon_game_state_globals.buffer_size_to_persist,
                0,
                k_game_state_async_priority,
                k_game_state_async_category_sync_write,
                true,
                &bytes_written,
                &completion_flag);
            async_yield_until_done_internal(&completion_flag, true, false);
            xenon_game_state_globals.file_manager.set_valid_for_read(
                xenon_game_state_globals.working_file_identifier,
                bytes_written == xenon_game_state_globals.buffer_size_to_persist);
        }

        if (!xenon_game_state_globals.file_manager.get_valid_for_read(xenon_game_state_globals.working_file_identifier))
        {
            generate_event(_event_error, "saved game state file became invalid for reading during synchronous game_state_write_to_file_storage()");
        }
        xenon_game_state_globals.working_file_identifier = NONE;
    }
}

static void game_state_write_to_memory_storage(long storage_index)
{
    xenon_game_state_globals.game_state_storage_buffer_valid = false;
    memcpy(
        xenon_game_state_globals.game_state_storage_buffer,
        xenon_game_state_globals.buffer,
        xenon_game_state_globals.buffer_size_to_persist);
    xenon_game_state_globals.game_state_storage_buffer_size = xenon_game_state_globals.buffer_size_to_persist;
    game_state_security_write_signature(false, xenon_game_state_globals.game_state_storage_buffer);
    xenon_game_state_globals.game_state_storage_buffer_valid = true;
}

static bool game_state_file_storage_is_valid(long storage_index)
{
    long file_identifier = xenon_game_state_globals.runtime_manifest.file_identifiers[storage_index];
    bool valid = false;
    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(1403, file_identifier != NONE);
    valid = xenon_game_state_globals.file_manager.get_valid_for_read(file_identifier);
    return valid;
}

static bool game_state_memory_storage_is_valid(long storage_index)
{
    return xenon_game_state_globals.game_state_storage_buffer_valid;
}

static bool game_state_read_from_file_storage(long storage_index, long game_state_proc_flags)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1422, xenon_game_state_globals.allocated);
    assert_tag_debug_untracked_jul_11_2011(1423, xenon_game_state_globals.file_manager.initialized());
    assert_tag_debug_untracked_jul_11_2011(1426, game_state_proc_globals_get_state()==_game_state_proc_state_none);

    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(1430, xenon_game_state_globals.async_buffer==NULL);

    long file_identifier = xenon_game_state_globals.runtime_manifest.file_identifiers[storage_index];
    if (xenon_game_state_globals.file_manager.get_valid_for_read(file_identifier))
    {
        void * temp_buffer = game_state_allocate_temporary_buffer(xenon_game_state_globals.buffer_size_to_persist);
        if (temp_buffer == NULL)
        {
            generate_event(_event_critical, "game_state: game state read from file unable to allocate temporary buffer, must load in-place (DANGER!)");
            game_state_call_before_load_procs(game_state_proc_flags);
            main_loop_pregame_disable_push();
        }

        {
            c_async_completion_flag read_done(0);
            c_synchronized_int32 bytes_read(0);
            async_read_position(
                xenon_game_state_globals.file_manager.get_file_handle(file_identifier),
                temp_buffer != NULL ? temp_buffer : xenon_game_state_globals.buffer,
                xenon_game_state_globals.buffer_size_to_persist,
                0,
                k_game_state_async_priority,
                k_game_state_async_category_io,
                &bytes_read,
                &read_done);
            async_yield_until_done_internal(&read_done, false, false);
            success = (bytes_read == xenon_game_state_globals.buffer_size_to_persist);
            if (!success)
            {
                generate_event(
                    _event_error,
                    "game_state: game state read from file failed (%s), bytes_read %d!=%d",
                    temp_buffer != NULL ? "not-in-place" : "in-place",
                    bytes_read,
                    xenon_game_state_globals.buffer_size_to_persist);
            }
        }

        if (temp_buffer != NULL)
        {
            if (success)
            {
                success = success & game_state_security_verify_signature_secure(temp_buffer);
                if (success)
                {
                    game_state_call_before_load_procs(game_state_proc_flags);
                    memcpy(xenon_game_state_globals.buffer, temp_buffer, xenon_game_state_globals.buffer_size_to_persist);
                    game_state_buffer_handle_read();
                    game_state_call_after_load_procs(game_state_proc_flags);
                }
                else
                {
                    generate_event(_event_error, "game_state: game state read from file failed signature check in temporary buffer, cannot load but no harm done");
                }
            }
        }
        else
        {
            success = success & game_state_security_verify_signature_secure(NULL);
            if (!success)
            {
                generate_event(_event_critical, "game_state: game state read from file failed in-place signature check, we are toast");
            }
            game_state_buffer_handle_read();
            game_state_call_after_load_procs(game_state_proc_flags);
            main_loop_pregame_disable_pop();
        }

        if (temp_buffer != NULL)
        {
            game_state_free_temporary_buffer(temp_buffer, xenon_game_state_globals.buffer_size_to_persist);
        }
    }

    if (!success)
    {
        generate_event(_event_error, "couldn't read saved game file");
    }

    return success;
}

static bool game_state_read_header_from_file_storage(long storage_index, s_game_state_header * header)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1532, xenon_game_state_globals.allocated);
    assert_tag_debug_untracked_jul_11_2011(1533, xenon_game_state_globals.file_manager.initialized());
    assert_tag_debug_untracked_jul_11_2011(1536, game_state_proc_globals_get_state()==_game_state_proc_state_none);

    game_state_yield_until_done();
    assert_tag_debug_untracked_jul_11_2011(1540, xenon_game_state_globals.async_buffer==NULL);

    long file_identifier = xenon_game_state_globals.runtime_manifest.file_identifiers[storage_index];
    if (xenon_game_state_globals.file_manager.get_valid_for_read(file_identifier))
    {
        c_async_completion_flag read_done(0);
        c_synchronized_int32 bytes_read(0);
        long const length = sizeof(s_game_state_header);
        async_read_position(
            xenon_game_state_globals.file_manager.get_file_handle(file_identifier),
            header,
            length,
            0,
            k_game_state_async_priority,
            k_game_state_async_category_io,
            &bytes_read,
            &read_done);
        async_yield_until_done_internal(&read_done, false, false);
        success = (bytes_read == length);
        if (!success)
        {
            generate_event(
                _event_error,
                "game_state: game state header read from file failed, bytes_read %d!=%d",
                bytes_read,
                sizeof(s_game_state_header));
        }
    }

    return success;
}

static void game_state_dereference_and_initialize_runtime_manifest(void)
{
    xenon_game_state_globals.file_manager.validate();

    long slot_count = xenon_game_state_globals.runtime_manifest.file_identifiers.get_count();
    for (long slot_index = 0; slot_index < slot_count; slot_index++)
    {
        long identifier = xenon_game_state_globals.runtime_manifest.file_identifiers[slot_index];
        if (identifier != NONE)
        {
            xenon_game_state_globals.file_manager.decrement_refrence(
                c_game_state_xenon_storage_file_manager::_reference_game,
                slot_index,
                identifier);
        }
    }

    assert_tag_debug_untracked_jul_11_2011(1602, xenon_game_state_globals.file_manager.get_referenced_count_by_type( c_game_state_xenon_storage_file_manager::_reference_game) == 0);
    xenon_game_state_globals.runtime_manifest.initialize();
    xenon_game_state_globals.file_manager.validate();
}

static bool game_state_read_from_memory_storage(long storage_index, long game_state_proc_flags)
{
    bool success = false;
    if (xenon_game_state_globals.game_state_storage_buffer_valid)
    {
        assert_tag_debug_untracked_jul_11_2011(1621, xenon_game_state_globals.buffer_size_to_persist == xenon_game_state_globals.game_state_storage_buffer_size);
        if (game_state_security_verify_signature_secure(xenon_game_state_globals.game_state_storage_buffer))
        {
            game_state_call_before_load_procs(game_state_proc_flags);
            memcpy(
                xenon_game_state_globals.buffer,
                xenon_game_state_globals.game_state_storage_buffer,
                xenon_game_state_globals.buffer_size_to_persist);
            game_state_buffer_handle_read();
            game_state_call_after_load_procs(game_state_proc_flags);
            success = true;
        }
        else
        {
            generate_event(_event_error, "game_state: game state in memory buffer failed signature check, memory corruption?");
        }
    }

    if (!success)
    {
        generate_event(_event_error, "couldn't read saved game buffer");
    }

    return success;
}

static bool game_state_read_header_from_memory_storage(long storage_index, s_game_state_header * header)
{
    bool success = false;
    if (xenon_game_state_globals.game_state_storage_buffer_valid)
    {
        assert_tag_debug_untracked_jul_11_2011(1656, xenon_game_state_globals.buffer_size_to_persist == xenon_game_state_globals.game_state_storage_buffer_size);
        memcpy(header, xenon_game_state_globals.game_state_storage_buffer, sizeof(s_game_state_header));
        success = true;
    }

    if (!success)
    {
        generate_event(_event_error, "couldn't read saved game buffer");
    }

    return success;
}

void c_game_state_xenon_storage_file_manager::initialize(void)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(1678, !initialized());

    if (!initialize_storage_directory())
    {
        damaged_media_halt_and_display_error("game_state: couldn't initialize saved game directory (#%d)", GetLastError());
        success = false;
    }
    else
    {
        for (long file_index = 0; file_index < m_files.get_count(); file_index++)
        {
            if (!initialize_storage_file(file_index))
            {
                damaged_media_halt_and_display_error("game_state: couldn't initialize saved game file #%d (#%d)", file_index, GetLastError());
                success = false;
                break;
            }
        }
    }

    m_initialized = success;
}

void c_game_state_xenon_storage_file_manager::dispose(void)
{
    if (initialized())
    {
        for (long file_index = 0; file_index < m_files.get_count(); file_index++)
        {
            dispose_storage_file(file_index);
        }
        shell_flush_utility_drive();
        m_initialized = false;
    }
}

void c_game_state_xenon_storage_file_manager::clear(void)
{
    if (initialized())
    {
        for (long file_index = 0; file_index < m_files.get_count(); file_index++)
        {
            long identifier = get_identifier_from_file_index(file_index);
            s_game_state_storage_file * storage_file = get_storage_file_writable(identifier);
            storage_file->flags.clear();
            storage_file->game_reference_flags.clear();
            storage_file->saved_film_reference_flags.clear();
        }
    }
}

long c_game_state_xenon_storage_file_manager::allocate_file_storage(long slot_index)
{
    long new_storage_identifier = NONE;

    for (long file_index = 0; file_index < m_files.get_count(); file_index++)
    {
        long identifier = get_identifier_from_file_index(file_index);
        if (!get_referenced(identifier))
        {
            new_storage_identifier = identifier;
            increment_refrence(_reference_game, slot_index, new_storage_identifier);
            break;
        }
    }

    assert_tag_debug_untracked_jul_11_2011(1768, new_storage_identifier != NONE);
    return new_storage_identifier;
}

void c_game_state_xenon_storage_file_manager::increment_refrence(e_reference_type reference_type, long reference_identifier, long identifier)
{
    s_game_state_storage_file * storage_file = get_storage_file_writable(identifier);

    switch (reference_type)
    {
        case _reference_game:
            assert_tag_debug_untracked_jul_11_2011(1783, !storage_file->game_reference_flags.test(reference_identifier));
            storage_file->game_reference_flags.set(reference_identifier, true);
            break;

        case _reference_film:
            assert_tag_debug_untracked_jul_11_2011(1787, !storage_file->saved_film_reference_flags.test(reference_identifier));
            storage_file->saved_film_reference_flags.set(reference_identifier, true);
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(1791, "wat");
            break;
    }

    generate_event(
        _event_message,
        "networking:game_state: incrementing game state reference [type %d id %d slot %d game-count %d film-count %d vfr %s]",
        reference_type,
        reference_identifier,
        get_file_index_from_identifier(identifier),
        storage_file->game_reference_flags.count_set(),
        storage_file->saved_film_reference_flags.count_set(),
        get_valid_for_read(identifier) ? "YES" : "NO");
}

void c_game_state_xenon_storage_file_manager::decrement_refrence(e_reference_type reference_type, long reference_identifier, long identifier)
{
    s_game_state_storage_file * storage_file = get_storage_file_writable(identifier);
    bool was_valid_for_read = get_valid_for_read(identifier);

    switch (reference_type)
    {
        case _reference_game:
            assert_tag_debug_untracked_jul_11_2011(1817, storage_file->game_reference_flags.test(reference_identifier));
            storage_file->game_reference_flags.set(reference_identifier, false);
            break;

        case _reference_film:
            assert_tag_debug_untracked_jul_11_2011(1821, storage_file->saved_film_reference_flags.test(reference_identifier));
            storage_file->saved_film_reference_flags.set(reference_identifier, false);
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(1825, "wat");
            break;
    }

    if (storage_file->game_reference_flags.is_clear() && storage_file->saved_film_reference_flags.is_clear())
    {
        set_valid_for_read(identifier, false);
    }

    generate_event(
        _event_message,
        "networking:game_state: decrementing game state reference [type %d id %d slot %d game-count %d film-count %d was vfr %s]",
        reference_type,
        reference_identifier,
        get_file_index_from_identifier(identifier),
        storage_file->game_reference_flags.count_set(),
        storage_file->saved_film_reference_flags.count_set(),
        was_valid_for_read ? "YES" : "NO");
}

void c_game_state_xenon_storage_file_manager::set_valid_for_read(long identifier, bool valid_for_read)
{
    s_game_state_storage_file * storage_file = get_storage_file_writable(identifier);
    storage_file->flags.set(_game_state_storage_file_valid_for_read_bit, valid_for_read);
}

bool c_game_state_xenon_storage_file_manager::initialized(void) const
{
    return m_initialized;
}

bool c_game_state_xenon_storage_file_manager::get_referenced(long identifier) const
{
    s_game_state_storage_file const * storage_file = get_storage_file(identifier);
    bool game_referenced = !storage_file->game_reference_flags.is_clear();
    bool film_referenced = !storage_file->saved_film_reference_flags.is_clear();
    return game_referenced || film_referenced;
}

bool c_game_state_xenon_storage_file_manager::get_referenced_by_type(e_reference_type reference_type, long identifier) const
{
    s_game_state_storage_file const * storage_file = get_storage_file(identifier);
    bool referenced = false;

    switch (reference_type)
    {
        case _reference_game:
            referenced = !storage_file->game_reference_flags.is_clear();
            break;

        case _reference_film:
            referenced = !storage_file->saved_film_reference_flags.is_clear();
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(1890, "wat");
            break;
    }

    return referenced;
}

bool c_game_state_xenon_storage_file_manager::get_valid_for_read(long identifier) const
{
    s_game_state_storage_file const * storage_file = get_storage_file(identifier);
    assert_tag_debug_untracked_jul_11_2011(1902, get_referenced(identifier));
    return storage_file->flags.test(_game_state_storage_file_valid_for_read_bit);
}

s_file_handle c_game_state_xenon_storage_file_manager::get_file_handle(long identifier) const
{
    s_game_state_storage_file const * storage_file = get_storage_file(identifier);
    assert_tag_debug_untracked_jul_11_2011(1912, get_referenced(identifier));
    return storage_file->file_handle;
}

s_file_handle c_game_state_xenon_storage_file_manager::get_file_handle_allow_unreferenced(long identifier) const
{
    s_game_state_storage_file const * storage_file = get_storage_file(identifier);
    return storage_file->file_handle;
}

long c_game_state_xenon_storage_file_manager::get_referenced_count(void) const
{
    long referenced_count = 0;

    for (long file_index = 0; file_index < m_files.get_count(); file_index++)
    {
        long identifier = get_identifier_from_file_index(file_index);
        if (get_referenced(identifier))
        {
            referenced_count++;
        }
    }

    return referenced_count;
}

long c_game_state_xenon_storage_file_manager::get_referenced_count_by_type(e_reference_type reference_type) const
{
    long referenced_count = 0;

    for (long file_index = 0; file_index < m_files.get_count(); file_index++)
    {
        long identifier = get_identifier_from_file_index(file_index);
        if (get_referenced_by_type(reference_type, identifier))
        {
            referenced_count++;
        }
    }

    return referenced_count;
}

void c_game_state_xenon_storage_file_manager::verify_identifier(long identifier) const
{
    get_file_index_from_identifier(identifier);
}

void c_game_state_xenon_storage_file_manager::validate(void) const
{
    long film_reference_count = xenon_game_state_globals.file_manager.get_referenced_count_by_type(c_game_state_xenon_storage_file_manager::_reference_film);
    assert_tag_debug_untracked_jul_11_2011(1977, xenon_game_state_globals.file_manager.get_referenced_count_by_type( c_game_state_xenon_storage_file_manager::_reference_game) <= k_saved_game_storage_max_count);
    if (!game_is_playback())
    {
        assert_tag_debug_untracked_jul_11_2011(1981, film_reference_count == 0);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(1985, film_reference_count <= k_game_state_xenon_film_reference_storage_file_count);
    }
}

bool c_game_state_xenon_storage_file_manager::initialize_storage_directory(void)
{
    bool success = true;
    c_static_string<256> directory_path;
    s_file_reference directory;

    directory_path.print("cache1:\\savegames");
    file_reference_create_from_path(&directory, directory_path.get_string(), true);
    if (!file_exists(&directory) && !file_create(&directory))
    {
        success = false;
    }

    return success;
}

bool c_game_state_xenon_storage_file_manager::initialize_storage_file(long file_index)
{
    bool success = true;
    c_static_string<256> path;
    c_async_completion_flag async_done;
    c_synchronized_int32 resize_result(0);
    // The original initializes and records the create task ID, then waits on async_done without reading the ID.
    s_async_task_id async_task_id = k_invalid_async_task_id;

    path.print("cache1:\\savegames\\savegame_%d.bin", file_index);
    async_task_id = async_create_file(
        path,
        FLAG(_file_open_read_bit) | FLAG(_file_open_write_bit),
        _file_open_disposition_open_always,
        0,
        k_game_state_async_priority,
        k_game_state_async_category_io,
        &m_files[file_index].file_handle,
        &async_done);
    async_yield_until_done_internal(&async_done, false, false);

    if (file_handle_is_valid(m_files[file_index].file_handle))
    {
        async_set_file_size(
            m_files[file_index].file_handle,
            k_game_state_file_size,
            k_game_state_async_priority,
            k_game_state_async_category_io,
            &resize_result,
            &async_done);
        async_yield_until_done_internal(&async_done, false, false);
    }

    if (resize_result.peek() != 1)
    {
        success = false;
    }

    return success;
}

void c_game_state_xenon_storage_file_manager::dispose_storage_file(long file_index)
{
    c_async_completion_flag completion_flag;
    async_close_file(
        m_files[file_index].file_handle,
        k_game_state_async_priority,
        k_game_state_async_category_io,
        &completion_flag);
    async_yield_until_done_internal(&completion_flag, false, false);
    memset(&m_files[file_index].file_handle, 0, sizeof(s_file_handle));
}

s_game_state_storage_file * c_game_state_xenon_storage_file_manager::get_storage_file_writable(long identifier)
{
    s_game_state_storage_file * storage_file = NULL;
    long file_index = get_file_index_from_identifier(identifier);
    storage_file = &m_files[file_index];
    return storage_file;
}

s_game_state_storage_file const * c_game_state_xenon_storage_file_manager::get_storage_file(long identifier) const
{
    s_game_state_storage_file const * storage_file = NULL;
    long file_index = get_file_index_from_identifier(identifier);
    storage_file = &m_files[file_index];
    return storage_file;
}

long c_game_state_xenon_storage_file_manager::get_file_index_from_identifier(long identifier) const
{
    long file_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(2103, identifier != NONE);
    file_index = identifier & 0xFFFF;
    assert_tag_debug_untracked_jul_11_2011(2107, get_identifier_from_file_index(file_index) == identifier);
    return file_index;
}

long c_game_state_xenon_storage_file_manager::get_identifier_from_file_index(long file_index) const
{
    long identifier_out = 0;
    unsigned short const magic = k_game_state_storage_file_identifier_magic;
    assert_tag_debug_untracked_jul_11_2011(2118, VALID_INDEX(file_index, m_files.get_count()));
    identifier_out = (magic << 16) | file_index;
    assert_tag_debug_untracked_jul_11_2011(2122, identifier_out != NONE);
    return identifier_out;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
