/* ---------- headers */

#include <string.h>
#include "omaha\networking\logic\storage\network_storage_manifest.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\async_xoverlapped_memory.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "baselib\system_time_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\network_storage_manifest.cpp"

/* ---------- constants */

enum
{
    k_milliseconds_per_second = 1000,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

bool g_network_storage_manifest_initialized = false;

/* ---------- public code */

void network_storage_manifest_initialize(void)
{
    c_network_storage_manifest * manifest = c_network_storage_manifest::get();
    if (manifest != 0)
    {
        new (manifest, _overlapped_allocation_marker) c_network_storage_manifest();
        manifest->initialize();
        g_network_storage_manifest_initialized = true;
    }
}

void network_storage_manifest_dispose(void)
{
}

void network_storage_manifest_update(void)
{
    c_network_storage_manifest * manifest = c_network_storage_manifest::get();
    if (manifest != 0)
    {
        manifest->update();
    }
}

e_network_file_load_status network_storage_manifest_get_load_status(void)
{
    e_network_file_load_status status = _network_file_load_none;
    c_network_storage_manifest * manifest = c_network_storage_manifest::get();
    if (manifest != 0)
    {
        status = manifest->get_load_status();
    }
    return status;
}

bool network_storage_manifest_initialized(void)
{
    return g_network_storage_manifest_initialized;
}

c_network_storage_manifest::c_network_storage_manifest(void)
{
}

c_network_storage_manifest * c_network_storage_manifest::get(void)
{
    c_network_storage_manifest * manifest = 0;
    void * working_memory = 0;
    long working_memory_size = 0;
    security_get_working_memory(_secure_memory_region_signature_manifest, &working_memory, &working_memory_size);
    if (working_memory != 0 && static_cast<unsigned int>(working_memory_size) >= sizeof(c_network_storage_manifest))
    {
        manifest = static_cast<c_network_storage_manifest *>(working_memory);
    }
    else
    {
        generate_event(_event_critical, "c_network_storage_manifest: couldn't get secure working memory");
    }
    return manifest;
}

void c_network_storage_manifest::initialize(void)
{
    clear_untracked_entries();
}

void c_network_storage_manifest::update(void)
{
    long now = static_cast<long>(system_milliseconds());
    for (long entry_index = 0; static_cast<unsigned int>(entry_index) < NUMBEROF(m_untracked_entries); entry_index++)
    {
        if (untracked_slot_valid(entry_index)
            && m_untracked_entries[entry_index].expiration_milliseconds != NONE
            && now > m_untracked_entries[entry_index].expiration_milliseconds)
        {
            c_network_storage_cache::get()->remove(&m_untracked_entries[entry_index].cache_key);
            memset(&m_untracked_entries[entry_index], 0, sizeof(m_untracked_entries[entry_index]));
        }
    }
}

void c_network_storage_manifest::clear_untracked_entries(void)
{
    memset(m_untracked_entries, 0, sizeof(m_untracked_entries));
}

long c_network_storage_manifest::get_cache_entry_index(s_network_storage_cache_key const * cache_key)
{
    s_network_storage_title_files * title_files = network_storage_files_get_title_files();
    long manifest_index = NONE;

    if (title_files->online_file_manifest.ready_with_data())
    {
        s_online_file_manifest_runtime const * manifest = title_files->online_file_manifest.get();
        for (long manifest_entry_index = 0; manifest_entry_index < manifest->entry_count; manifest_entry_index++)
        {
            if (cache_key->equals(&manifest->entries[manifest_entry_index].cache_key))
            {
                manifest_index = manifest_entry_index | k_entry_index_tracked_flag;
                break;
            }
        }
    }

    if (manifest_index == NONE)
    {
        for (long entry_index = 0; static_cast<unsigned int>(entry_index) < NUMBEROF(m_untracked_entries); entry_index++)
        {
            if (m_untracked_entries[entry_index].state != _entry_state_none
                && m_untracked_entries[entry_index].state != _entry_state_tracked
                && cache_key->equals(&m_untracked_entries[entry_index].cache_key))
            {
                manifest_index = entry_index;
                break;
            }
        }
    }

    return manifest_index;
}

c_network_storage_manifest::e_entry_state c_network_storage_manifest::get_entry_state(long cache_entry_index, s_network_storage_cache_key const * cache_key)
{
    e_entry_state result = _entry_state_none;
    s_network_storage_title_files * title_files = network_storage_files_get_title_files();

    if (!title_files->online_file_manifest.ready_with_data())
    {
        result = _entry_state_no_manifest;
    }
    else if (cache_entry_index == NONE)
    {
        result = _entry_state_none;
    }
    else if (cache_entry_index & k_entry_index_tracked_flag)
    {
        result = _entry_state_tracked;
        s_online_file_manifest_runtime const * manifest = title_files->online_file_manifest.get();
        long cache_entry_absolute_index = cache_entry_index & k_entry_index_mask;
        assert_tag_debug_untracked_jul_11_2011(223, cache_key->equals(&manifest->entries[cache_entry_absolute_index].cache_key));
    }
    else
    {
        long cache_entry_absolute_index = cache_entry_index & k_entry_index_mask;
        result = m_untracked_entries[cache_entry_absolute_index].state;
        assert_tag_debug_untracked_jul_11_2011(233, cache_key->equals(&m_untracked_entries[cache_entry_absolute_index].cache_key));
    }

    return result;
}

e_network_file_load_status c_network_storage_manifest::get_load_status(void)
{
    e_network_file_load_status status = _network_file_load_in_progress;
    s_network_storage_title_files * title_files = network_storage_files_get_title_files();

    if (title_files->online_file_manifest.ready_with_data())
    {
        status = _network_files_load_complete;
    }
    else if (title_files->online_file_manifest.failed())
    {
        status = _network_files_load_error;
    }

    return status;
}

long c_network_storage_manifest::get_last_downloaded_time(long cache_entry_index, s_network_storage_cache_key const * cache_key)
{
    long result = 0;
    s_network_storage_title_files * title_files = network_storage_files_get_title_files();

    if (title_files->online_file_manifest.ready_with_data() && (cache_entry_index & k_entry_index_tracked_flag))
    {
        long cache_entry_absolute_index = cache_entry_index & k_entry_index_mask;
        result = m_manifest_entry_last_download_time[cache_entry_absolute_index];
        s_online_file_manifest_runtime const * manifest = title_files->online_file_manifest.get();
        assert_tag_debug_untracked_jul_11_2011(278, cache_key->equals(&manifest->entries[cache_entry_absolute_index].cache_key));
    }

    return result;
}

bool c_network_storage_manifest::get_hash(long cache_entry_index, s_network_storage_cache_key const * cache_key, s_network_http_request_hash * hash)
{
    assert_tag_debug_untracked_jul_11_2011(291, cache_key);
    assert_tag_debug_untracked_jul_11_2011(292, hash);
    assert_tag_debug_untracked_jul_11_2011(293, cache_entry_index!=NONE);

    bool result = false;
    long now = static_cast<long>(system_milliseconds());

    if (cache_entry_index & k_entry_index_tracked_flag)
    {
        s_network_storage_title_files * title_files = network_storage_files_get_title_files();
        if (title_files->online_file_manifest.ready_with_data())
        {
            s_online_file_manifest_runtime const * manifest = title_files->online_file_manifest.get();
            long cache_entry_absolute_index = cache_entry_index & k_entry_index_mask;
            *hash = manifest->entries[cache_entry_absolute_index].hash;
            result = true;
        }
    }
    else
    {
        long cache_entry_absolute_index = cache_entry_index & k_entry_index_mask;
        assert_tag_debug_untracked_jul_11_2011(315, m_untracked_entries[cache_entry_absolute_index].state==_entry_state_untracked_success);
        if (m_untracked_entries[cache_entry_absolute_index].state == _entry_state_untracked_success)
        {
            assert_tag_debug_untracked_jul_11_2011(318, untracked_slot_valid(cache_entry_absolute_index));
            if (now <= m_untracked_entries[cache_entry_absolute_index].expiration_milliseconds)
            {
                *hash = m_untracked_entries[cache_entry_absolute_index].hash;
                result = true;
            }
        }
    }

    return result;
}

bool c_network_storage_manifest::untracked_slot_valid(long entry_index) const
{
    assert_tag_debug_untracked_jul_11_2011(334, VALID_INDEX(entry_index, NUMBEROF(m_untracked_entries)));
    return (m_untracked_entries[entry_index].state == _entry_state_untracked_success
        || m_untracked_entries[entry_index].state == _entry_state_untracked_file_not_found);
}

void c_network_storage_manifest::add_untracked_entry(s_network_storage_cache_key const * cache_key, s_network_http_request_hash const * hash, long untracked_lifetime_seconds)
{
    long entry_to_use_index = NONE;
    long earliest_expiration_milliseconds = 0x7FFFFFFF;

    for (long entry_index = 0; static_cast<unsigned int>(entry_index) < NUMBEROF(m_untracked_entries); entry_index++)
    {
        if (untracked_slot_valid(entry_index)
            && cache_key->equals(&m_untracked_entries[entry_index].cache_key))
        {
            entry_to_use_index = entry_index;
            break;
        }
    }

    if (entry_to_use_index == NONE)
    {
        for (long entry_index = 0; static_cast<unsigned int>(entry_index) < NUMBEROF(m_untracked_entries); entry_index++)
        {
            if (!untracked_slot_valid(entry_index))
            {
                entry_to_use_index = entry_index;
                break;
            }
            else if (m_untracked_entries[entry_index].expiration_milliseconds < earliest_expiration_milliseconds)
            {
                entry_to_use_index = entry_index;
                earliest_expiration_milliseconds = m_untracked_entries[entry_index].expiration_milliseconds;
            }
        }
    }

    assert_tag_debug_untracked_jul_11_2011(376, entry_to_use_index != NONE);

    m_untracked_entries[entry_to_use_index].cache_key = *cache_key;
    if (hash != 0)
    {
        m_untracked_entries[entry_to_use_index].hash = *hash;
        m_untracked_entries[entry_to_use_index].state = _entry_state_untracked_success;
    }
    else
    {
        m_untracked_entries[entry_to_use_index].state = _entry_state_untracked_file_not_found;
    }
    m_untracked_entries[entry_to_use_index].expiration_milliseconds = static_cast<long>(system_milliseconds()) + untracked_lifetime_seconds * k_milliseconds_per_second;
}

void c_network_storage_manifest::tracked_entry_was_downloaded(s_network_storage_cache_key const * cache_key)
{
    s_network_storage_title_files * title_files = network_storage_files_get_title_files();
    if (title_files->online_file_manifest.ready_with_data())
    {
        s_online_file_manifest_runtime const * manifest = title_files->online_file_manifest.get();
        for (long cache_entry_index = 0; cache_entry_index < manifest->entry_count; cache_entry_index++)
        {
            if (cache_key->equals(&manifest->entries[cache_entry_index].cache_key))
            {
                m_manifest_entry_last_download_time[cache_entry_index] = static_cast<long>(system_milliseconds());
                break;
            }
        }
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
