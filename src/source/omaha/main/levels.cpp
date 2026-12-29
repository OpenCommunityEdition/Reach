#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\main\\levels.cpp"

/* ---------- headers */

#include <string.h>
#include <stdlib.h>

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\main\levels.h"
#include "omaha\cache\cache_files.h"
#include "omaha\cseries\async_spasm.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\cseries\language.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\files.h"
#include "omaha\toolbox\file_helpers.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\threadlib\async\async.h"

/* ---------- constants */

#define BLF_SWAP_LONG(VALUE) \
    ((static_cast<unsigned long>(VALUE) >> 24) | \
        ((static_cast<unsigned long>(VALUE) >> 8) & 0x0000FF00ul) | \
        ((static_cast<unsigned long>(VALUE) << 8) & 0x00FF0000ul) | \
        (static_cast<unsigned long>(VALUE) << 24))

#ifndef _XBOX_H_
extern "C" unsigned long __stdcall XContentQueryVolumeDeviceType(char const * szRootName, unsigned long * pdwVolumeType, void * pOverlapped);
#endif

#ifndef XCONTENTDEVICETYPE_HDD
#define XCONTENTDEVICETYPE_HDD 1
#endif

enum
{
    k_async_priority_important_non_blocking = 6,
    k_async_category_saved_games = 9,
    k_file_name_bit = 1,
    k_file_extension_bit = 8,
    k_find_files_flag_default = 5,
    k_maximum_available_map_mask_entries = 64
};

e_map_id const k_main_menu_map_id = static_cast<e_map_id>(0x10231971);
e_map_id const _map_id_first = static_cast<e_map_id>(0);

/* ---------- definitions */

/* ---------- prototypes */

extern c_allocation_interface * g_runtime_state_allocation;

extern bool main_menu_has_performed_startup_sequence(void);
extern bool font_package_cache_busy(void);
extern bool bink_playback_active(void);
extern void main_loop_pregame(void);
extern bool shell_running_off_hdd(void);
extern long network_configuration_get_map_index_from_map_id(e_map_id map_id);
extern bool user_interface_squad_get_map(e_campaign_id * out_campaign_id, e_map_id * out_map_id);
extern char const * tag_name_strip_path(char const * path);
extern int ustrnicmp(wchar_t const * first, wchar_t const * second, long count);
extern wchar_t * ustrnzcpy(wchar_t * destination, wchar_t const * source, long count);
extern int usnzprintf(wchar_t * destination, long count, wchar_t const * format, ...);
extern wchar_t * unicode_byte_swap_wchar_string(wchar_t * string, long count, e_byte_order byte_order);
extern char * csnzprintf(char * destination, unsigned int count, char const * format, ...);
extern long csstricmp(char const * first, char const * second);
extern unsigned int ascii_stristr(char const * haystack, char const * needle);

static e_dvd_find_files_stage operator++(e_dvd_find_files_stage & value, int __formal);
static e_async_completion levels_dvd_enumeration_callback(void * work);
static bool levels_begin_dvd_enumeration(void);
static void cache_files_revoke_and_forbid_map(long map_id, char const * scenario_path);
static void cache_files_register_dlc_map(long map_id, char const * scenario_path);
static bool levels_try_and_get_by_map_id(s_data_array * data_array, e_map_id map_id, s_level_datum * out_level);
static bool levels_find_path(s_data_array * data_array, e_map_id map_id, char * out_path, long maximum_characters);
static bool levels_find_map_name(s_data_array * data_array, e_map_id map_id, wchar_t * out_map_name, long max_map_name_length);
static void levels_process_level_configuration_file(s_file_reference * file, char const * source_directory_path, bool dlc_content);
static void levels_process_campaign_configuration_file(s_file_reference * file, char const * source_directory_path, bool dlc_content);
static void levels_add_campaign(s_blf_chunk_campaign const * campaign_data, bool must_byte_swap, char const * source_directory_path, bool dlc_content);
static s_level_datum const * levels_add_level(s_blf_chunk_scenario const * level_data, bool must_byte_swap, char const * source_directory_path, bool dlc_content);

/* ---------- globals */

static s_level_globals g_level_globals =
{
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    {},
    { k_invalid_async_task_id.m_id },
    {},
    c_async_completion_flag(c_synchronized_int32()),
    true,
    _language_invalid,
    false
};

/* ---------- public code */

void s_blf_chunk_campaign::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_campaign), k_version_major, k_version_minor);
    flags.clear();
    campaign_id = _campaign_id_none;
    memset(name, 0, sizeof(name));
    memset(description, 0, sizeof(description));
    memset(scenarios, _map_id_none, sizeof(scenarios));
}

void s_blf_chunk_scenario::initialize(void)
{
    header.setup(k_chunk_type, sizeof(s_blf_chunk_scenario), k_version_major, k_version_minor);
    map_id = _map_id_none;
    flags.clear();
    memset(name, 0, sizeof(name));
    memset(description, 0, sizeof(description));
    memset(image_file_base, 0, sizeof(image_file_base));
    memset(scenario_file, 0, sizeof(scenario_file));
    mp_minimum_desired_players = 0;
    mp_maximum_desired_players = 0;
    memset(maximum_teams, 0, sizeof(maximum_teams));
    multiplayer_object_types.clear();
}

void levels_initialize(void)
{
    memset(&g_level_globals, 0, sizeof(s_level_globals));

    g_level_globals.enumeration_task.m_id = k_invalid_async_task_id.m_id;

    g_level_globals.campaigns = data_new("campaigns", k_maximum_number_of_campaigns, sizeof(s_campaign_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 227, g_runtime_state_allocation);
#line 228
    assert_tag_debug_untracked_jul_11_2011(228, g_level_globals.campaigns!=NULL);

    g_level_globals.campaign_levels = data_new("campaign levels", k_maximum_number_of_campaign_maps, sizeof(s_level_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 230, g_runtime_state_allocation);
#line 231
    assert_tag_debug_untracked_jul_11_2011(231, g_level_globals.campaign_levels!=NULL);

    g_level_globals.campaign_insertions = data_new("campaign insertions", k_maximum_number_of_campaign_insertions, sizeof(s_level_insertion_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 233, g_runtime_state_allocation);
#line 234
    assert_tag_debug_untracked_jul_11_2011(234, g_level_globals.campaign_insertions!=NULL);

    g_level_globals.multiplayer_levels = data_new("multiplayer levels", k_maximum_number_of_multiplayer_maps, sizeof(s_level_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 236, g_runtime_state_allocation);
#line 237
    assert_tag_debug_untracked_jul_11_2011(237, g_level_globals.multiplayer_levels!=NULL);

    g_level_globals.firefight_levels = data_new("firefight levels", k_maximum_number_of_firefight_maps, sizeof(s_level_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 239, g_runtime_state_allocation);
#line 240
    assert_tag_debug_untracked_jul_11_2011(240, g_level_globals.firefight_levels!=NULL);

    data_make_valid(g_level_globals.campaigns);
    data_make_valid(g_level_globals.campaign_levels);
    data_make_valid(g_level_globals.campaign_insertions);
    data_make_valid(g_level_globals.multiplayer_levels);
    data_make_valid(g_level_globals.firefight_levels);

    g_level_globals.main_menu.flags.clear();
    g_level_globals.main_menu.flags.set(_level_is_main_menu_bit, true);
    g_level_globals.main_menu.map_id = k_main_menu_map_id;
    csstrnzcpy(g_level_globals.main_menu.scenario_file, k_main_menu_scenario_tag, sizeof(g_level_globals.main_menu.scenario_file));

    g_level_globals.need_to_enumerate_dvd = true;
    g_level_globals.disk_language = _language_invalid;
    g_level_globals.initialized = true;

    levels_dlc_initialize();
}

void levels_dispose(void)
{
    levels_dlc_dispose();

    if (g_level_globals.enumeration_in_progress())
    {
        if (async_task_id_is_valid(g_level_globals.enumeration_task))
        {
            async_yield_until_done_internal(&g_level_globals.finished, false, false);
        }
    }

    g_level_globals.initialized = false;

    data_make_invalid(g_level_globals.campaigns);
    data_make_invalid(g_level_globals.campaign_levels);
    data_make_invalid(g_level_globals.campaign_insertions);
    data_make_invalid(g_level_globals.multiplayer_levels);
    data_make_invalid(g_level_globals.firefight_levels);

    if (g_level_globals.campaigns != NULL)
    {
        data_dispose(g_level_globals.campaigns, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 301);
    }
    if (g_level_globals.campaign_levels != NULL)
    {
        data_dispose(g_level_globals.campaign_levels, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 305);
    }
    if (g_level_globals.campaign_insertions != NULL)
    {
        data_dispose(g_level_globals.campaign_insertions, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 309);
    }
    if (g_level_globals.multiplayer_levels != NULL)
    {
        data_dispose(g_level_globals.multiplayer_levels, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 313);
    }
    if (g_level_globals.firefight_levels != NULL)
    {
        data_dispose(g_level_globals.firefight_levels, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 317);
    }
}

bool s_level_globals::enumeration_in_progress(void) const
{
    return async_task_id_is_valid(enumeration_task) && finished.peek() == 0;
}

void levels_initialize_for_new_map(void)
{
}

void levels_dispose_from_old_map(void)
{
    levels_close_all_dlc(true);
}

void levels_update(void)
{
    if (g_level_globals.need_to_enumerate_dvd && main_menu_has_performed_startup_sequence() && !font_package_cache_busy() && !g_level_globals.enumeration_in_progress())
    {
        levels_begin_dvd_enumeration();
    }

    if (async_task_id_is_valid(g_level_globals.enumeration_task) && g_level_globals.finished.peek() == 1)
    {
        g_level_globals.enumeration_task.m_id = k_invalid_async_task_id.m_id;
    }

    levels_dlc_update();
}

bool levels_enumeration_in_progress(void)
{
    return !levels_dlc_is_ready() || g_level_globals.enumeration_in_progress();
}

bool levels_get_campaign_data(e_campaign_id campaign_id, s_campaign_datum * out_campaign_data)
{
    bool success = false;
#line 381
    assert_tag_debug_untracked_jul_11_2011(381, out_campaign_data!=NULL);

    if (g_level_globals.initialized && !levels_enumeration_in_progress() && campaign_id != _campaign_id_none)
    {
        c_data_iterator<s_campaign_datum> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next())
        {
            if (campaign_iterator.get_datum()->campaign_id == campaign_id)
            {
                memcpy(out_campaign_data, campaign_iterator.get_datum(), sizeof(s_campaign_datum));
                success = true;
                break;
            }
        }
    }

    return success;
}

void levels_get_campaign_ids(e_campaign_id * out_campaign_ids, long * in_out_count)
{
#line 409
    assert_tag_debug_untracked_jul_11_2011(409, out_campaign_ids!=NULL);
#line 410
    assert_tag_debug_untracked_jul_11_2011(410, in_out_count!=NULL);

    long maximum_count = *in_out_count;
    *in_out_count = 0;

    if (g_level_globals.initialized && !levels_enumeration_in_progress())
    {
        c_data_iterator<s_campaign_datum> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next() && *in_out_count < maximum_count)
        {
            out_campaign_ids[*in_out_count] = campaign_iterator.get_datum()->campaign_id;
            (*in_out_count)++;
        }
    }
}

void levels_get_campaign_map_ids(e_campaign_id campaign_id, e_map_id * out_map_ids, long * in_out_count)
{
#line 434
    assert_tag_debug_untracked_jul_11_2011(434, out_map_ids!=NULL);
#line 435
    assert_tag_debug_untracked_jul_11_2011(435, in_out_count!=NULL);

    long count = 0;
    if (g_level_globals.initialized && !levels_enumeration_in_progress() && campaign_id != _campaign_id_none)
    {
        s_campaign_datum * campaign = NULL;
        c_data_iterator<s_campaign_datum> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next())
        {
            if (campaign_iterator.get_datum()->campaign_id == campaign_id)
            {
                campaign = campaign_iterator.get_datum();
                break;
            }
        }

        if (campaign != NULL)
        {
            long maximum_count = *in_out_count;
            if (maximum_count > 0)
            {
                memset(out_map_ids, _map_id_none, static_cast<size_t>(maximum_count) * sizeof(e_map_id));

                while (count < maximum_count && campaign->map_ids[count] != 0 && campaign->map_ids[count] != _map_id_none)
                {
                    out_map_ids[count] = campaign->map_ids[count];
                    count++;
                }
            }
        }
    }

    *in_out_count = count;
}

bool levels_try_and_get_main_menu_map(s_level_datum * level)
{
#line 481
    assert_tag_debug_untracked_jul_11_2011(481, level!=NULL);

    c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
    memcpy(level, &g_level_globals.main_menu, sizeof(s_level_datum));
    return true;
}

bool levels_try_and_get_campaign_map(e_map_id map_id, s_level_datum * level)
{
#line 494
    assert_tag_debug_untracked_jul_11_2011(494, level!=NULL);

    return levels_try_and_get_by_map_id(g_level_globals.campaign_levels, map_id, level);
}

bool levels_try_and_get_campaign_insertion(e_map_id map_id, s_level_insertion_datum * insertion)
{
    bool success = false;
#line 505
    assert_tag_debug_untracked_jul_11_2011(505, insertion);

    if (g_level_globals.initialized && map_id != _map_id_none)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_level_insertion_datum> iterator;
        iterator.begin(g_level_globals.campaign_insertions);
        while (iterator.next())
        {
            s_level_insertion_datum * insertion_datum = iterator.get_datum();
            if (*reinterpret_cast<e_map_id *>(insertion_datum->m_data_004) == map_id)
            {
                memcpy(insertion, insertion_datum, sizeof(s_level_insertion_datum));
                success = true;
                break;
            }
        }
    }

    return success;
}

bool levels_try_and_get_multiplayer_map(e_map_id map_id, s_level_datum * level)
{
#line 536
    assert_tag_debug_untracked_jul_11_2011(536, level!=NULL);

    return levels_try_and_get_by_map_id(g_level_globals.multiplayer_levels, map_id, level);
}

e_map_id levels_get_campaign_first_map_id(e_campaign_id campaign_id)
{
    e_map_id first_map_id = _map_id_none;
    if (g_level_globals.initialized && campaign_id != _campaign_id_none)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_campaign_datum> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next())
        {
            s_campaign_datum * campaign_datum = campaign_iterator.get_datum();
            if (campaign_datum->campaign_id == campaign_id)
            {
                first_map_id = campaign_datum->map_ids[0];
                break;
            }
        }
    }

    return first_map_id;
}

e_map_id levels_get_campaign_next_map_id(e_campaign_id campaign_id, e_map_id map_id)
{
    e_map_id next_map_id = _map_id_none;
    if (g_level_globals.initialized && campaign_id != _campaign_id_none && map_id != _map_id_none)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_campaign_datum> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next())
        {
            s_campaign_datum * campaign_datum = campaign_iterator.get_datum();
            if (campaign_datum->campaign_id == campaign_id)
            {
                for (size_t map_index = 0; map_index < NUMBEROF(campaign_datum->map_ids); map_index++)
                {
                    if (campaign_datum->map_ids[map_index] == map_id)
                    {
                        if (next_map_id != _map_id_none)
                        {
                            generate_event(_event_error, "campaign:map_id %d already exists.", next_map_id);
                        }
                        next_map_id = (map_index < NUMBEROF(campaign_datum->map_ids) - 1) ? campaign_datum->map_ids[map_index + 1] : _map_id_none;
                    }
                }
                break;
            }
        }
    }

    return next_map_id;
}

e_map_id levels_get_campaign_map_by_display_name(wchar_t * display_name)
{
    e_map_id map_id = _map_id_none;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_level_datum const> level_iterator;
        level_iterator.begin(g_level_globals.campaign_levels);
        while (level_iterator.next())
        {
            s_level_datum const * level_data = level_iterator.get_datum();
            if (ustrnicmp(display_name, level_data->name, NUMBEROF(level_data->name)) == 0)
            {
                map_id = level_data->map_id;
                break;
            }
        }
    }

    return map_id;
}

e_campaign_id levels_get_campaign_id_from_path(char const * path)
{
    e_campaign_id campaign_id = _campaign_id_none;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_campaign_datum> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next() && campaign_id == _campaign_id_none)
        {
            s_campaign_datum * campaign_datum = campaign_iterator.get_datum();
            for (size_t map_index = 0; map_index < NUMBEROF(campaign_datum->map_ids); map_index++)
            {
                if (campaign_datum->map_ids[map_index] != _map_id_none)
                {
                    s_level_datum level_data;
                    if (levels_try_and_get_campaign_map(campaign_datum->map_ids[map_index], &level_data) && strstr(level_data.scenario_file, path) != NULL)
                    {
                        campaign_id = campaign_datum->campaign_id;
                        break;
                    }
                }
                else
                {
                    break;
                }
            }
        }
    }

    return campaign_id;
}

long levels_get_campaign_level_index(e_campaign_id campaign_id, e_map_id map_id)
{
    long absolute_index = NONE;
    if (g_level_globals.initialized && map_id != _map_id_none)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_campaign_datum const> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next() && absolute_index == NONE)
        {
            s_campaign_datum const * campaign_datum = campaign_iterator.get_datum();
            if (campaign_datum->campaign_id == campaign_id)
            {
                for (size_t map_index = 0; map_index < NUMBEROF(campaign_datum->map_ids); map_index++)
                {
                    if (campaign_datum->map_ids[map_index] != _map_id_none)
                    {
                        s_level_datum level_data;
                        if (levels_try_and_get_campaign_map(campaign_datum->map_ids[map_index], &level_data) && level_data.map_id == map_id)
                        {
                            absolute_index = static_cast<long>(map_index);
                            break;
                        }
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
    }

    return absolute_index;
}

e_map_id levels_get_campaign_map_id_from_index(e_campaign_id campaign_id, short map_index)
{
#line 738
    assert_tag_debug_untracked_jul_11_2011(738, map_index >= 0);

    e_map_id map_id = _map_id_none;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_campaign_datum const> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next())
        {
            s_campaign_datum const * campaign_datum = campaign_iterator.get_datum();
            if (campaign_datum->campaign_id == campaign_id && map_index >= 0 && static_cast<size_t>(map_index) < NUMBEROF(campaign_datum->map_ids))
            {
                s_level_datum level_data;
                if (levels_try_and_get_campaign_map(campaign_datum->map_ids[map_index], &level_data))
                {
                    map_id = level_data.map_id;
                    break;
                }
            }
        }
    }

    return map_id;
}

bool levels_try_and_get_campaign_map_by_index(e_campaign_id campaign_id, short map_index, s_level_datum * out_level)
{
#line 771
    assert_tag_debug_untracked_jul_11_2011(771, map_index >= 0);
#line 772
    assert_tag_debug_untracked_jul_11_2011(772, out_level != NULL);

    bool success = false;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_campaign_datum const> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next())
        {
            s_campaign_datum const * campaign_datum = campaign_iterator.get_datum();
            if (campaign_datum->campaign_id == campaign_id && map_index >= 0 && static_cast<size_t>(map_index) < NUMBEROF(campaign_datum->map_ids))
            {
                s_level_datum level_data;
                if (levels_try_and_get_campaign_map(campaign_datum->map_ids[map_index], &level_data))
                {
                    memcpy(out_level, &level_data, sizeof(s_level_datum));
                    success = true;
                    break;
                }
            }
        }
    }

    return success;
}

long levels_get_campaign_level_count(e_campaign_id campaign_id)
{
    long result = 0;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_campaign_datum const> campaign_iterator;
        campaign_iterator.begin(g_level_globals.campaigns);
        while (campaign_iterator.next())
        {
            s_campaign_datum const * campaign_datum = campaign_iterator.get_datum();
            if (campaign_datum->campaign_id == campaign_id)
            {
                for (size_t map_index = 0; map_index < NUMBEROF(campaign_datum->map_ids); map_index++)
                {
                    if (campaign_datum->map_ids[map_index] != 0 && campaign_datum->map_ids[map_index] != _map_id_none)
                    {
                        result++;
                    }
                }
                break;
            }
        }
    }

    return result;
}

e_map_id levels_get_default_multiplayer_map_id(void)
{
    e_map_id map_id = _map_id_none;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_level_datum const> level_iterator;
        level_iterator.begin(g_level_globals.multiplayer_levels);
        while (level_iterator.next())
        {
            s_level_datum const * level_data = level_iterator.get_datum();
            if (level_data->map_id > 0 && levels_get_multiplayer_map_is_allowed(level_data->map_id))
            {
                map_id = (map_id == _map_id_none) ? level_data->map_id : (map_id > level_data->map_id ? level_data->map_id : map_id);
            }
        }
    }

    return map_id;
}

e_map_id levels_get_multiplayer_map_by_display_name(wchar_t * display_name)
{
    e_map_id map_id = _map_id_none;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_level_datum const> level_iterator;
        level_iterator.begin(g_level_globals.multiplayer_levels);
        while (level_iterator.next())
        {
            s_level_datum const * level_data = level_iterator.get_datum();
            if (ustrnicmp(display_name, level_data->name, NUMBEROF(level_data->name)) == 0)
            {
                map_id = level_data->map_id;
                break;
            }
        }
    }

    return map_id;
}

bool levels_get_multiplayer_map_is_allowed(e_map_id map_id)
{
    bool allowed = true;
    return allowed;
}

void levels_get_multiplayer_map_ids(e_map_id * out_map_ids, long * in_out_count)
{
#line 903
    assert_tag_debug_untracked_jul_11_2011(903, out_map_ids!=NULL);
#line 904
    assert_tag_debug_untracked_jul_11_2011(904, in_out_count!=NULL);

    long count = 0;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        long maximum_count = *in_out_count;
#line 915
        assert_tag_debug_untracked_jul_11_2011(915, maximum_count>0);

        memset(out_map_ids, _map_id_none, static_cast<size_t>(maximum_count) * sizeof(e_map_id));

        c_data_iterator<s_level_datum const> level_iterator;
        level_iterator.begin(g_level_globals.multiplayer_levels);
        while (level_iterator.next() && count < maximum_count)
        {
            e_map_id map_id = level_iterator.get_datum()->map_id;
            bool unique = true;
            for (long test_index = 0; test_index < count && unique; test_index++)
            {
                unique = map_id != out_map_ids[test_index];
            }

            if (unique)
            {
                out_map_ids[count] = map_id;
                count++;
            }
        }
    }

    *in_out_count = count;
}

unsigned __int64 levels_get_available_map_mask(void)
{
    unsigned __int64 available_map_mask = 0;

    {
        e_map_id map_ids[k_maximum_available_map_mask_entries];
        long map_count = NUMBEROF(map_ids);
        levels_get_multiplayer_map_ids(map_ids, &map_count);

        for (long map_index = 0; map_index < map_count; map_index++)
        {
            long index = levels_get_map_index(map_ids[map_index]);
            if (index != NONE)
            {
#line 959
                assert_tag_debug_untracked_jul_11_2011(959, VALID_INDEX(index, NUMBEROF(map_ids)));
#line 960
                assert_tag_debug_untracked_jul_11_2011(960, !TEST_BIT_64(available_map_mask, index));
                SET_BIT_64(available_map_mask, index, true);
            }
        }
    }

    {
        e_map_id map_ids[k_maximum_available_map_mask_entries];
        long map_count = NUMBEROF(map_ids);
        levels_get_firefight_map_ids(map_ids, &map_count);

        for (long map_index = 0; map_index < map_count; map_index++)
        {
            long index = levels_get_map_index(map_ids[map_index]);
            if (index != NONE)
            {
#line 980
                assert_tag_debug_untracked_jul_11_2011(980, VALID_INDEX(index, NUMBEROF(map_ids)));
#line 981
                assert_tag_debug_untracked_jul_11_2011(981, !TEST_BIT_64(available_map_mask, index));
                SET_BIT_64(available_map_mask, index, true);
            }
        }
    }

    {
        e_map_id map_ids[k_maximum_available_map_mask_entries];
        long map_count = NUMBEROF(map_ids);
        levels_get_campaign_map_ids(_campaign_id_default, map_ids, &map_count);

        for (long map_index = 0; map_index < map_count; map_index++)
        {
            long index = levels_get_map_index(map_ids[map_index]);
            if (index != NONE)
            {
#line 1001
                assert_tag_debug_untracked_jul_11_2011(1001, VALID_INDEX(index, NUMBEROF(map_ids)));
#line 1002
                assert_tag_debug_untracked_jul_11_2011(1002, !TEST_BIT_64(available_map_mask, index));
                SET_BIT_64(available_map_mask, index, true);
            }
        }
    }

    return available_map_mask;
}

bool levels_map_is_available(e_map_id map_id)
{
    unsigned __int64 available_map_mask = levels_get_available_map_mask();
    long map_index = levels_get_map_index(map_id);
    return TEST_BIT_64(available_map_mask, map_index);
}

long levels_get_map_index(e_map_id map_id)
{
    return network_configuration_get_map_index_from_map_id(map_id);
}

e_language levels_get_disk_language(void)
{
    return g_level_globals.disk_language;
}

e_map_id levels_get_default_firefight_map_id(void)
{
    e_map_id map_id = _map_id_none;
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_level_datum const> level_iterator;
        level_iterator.begin(g_level_globals.firefight_levels);
        while (level_iterator.next())
        {
            s_level_datum const * level_data = level_iterator.get_datum();
            if (level_data->map_id > 0)
            {
                map_id = (map_id == _map_id_none) ? level_data->map_id : (map_id > level_data->map_id ? level_data->map_id : map_id);
            }
        }
    }

    return map_id;
}

void levels_get_firefight_map_ids(e_map_id * out_map_ids, long * in_out_count)
{
#line 1063
    assert_tag_debug_untracked_jul_11_2011(1063, out_map_ids);
#line 1064
    assert_tag_debug_untracked_jul_11_2011(1064, in_out_count);
#line 1065
    assert_tag_debug_untracked_jul_11_2011(1065, *in_out_count > 0);

    long count = 0;
    if (g_level_globals.initialized && !levels_enumeration_in_progress())
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        long maximum_count = *in_out_count;

        c_data_iterator<s_level_datum const> level_iterator;
        level_iterator.begin(g_level_globals.firefight_levels);
        while (level_iterator.next() && count < maximum_count)
        {
            e_map_id map_id = level_iterator.get_datum()->map_id;
            bool unique = true;
            for (long test_index = 0; test_index < count && unique; test_index++)
            {
                unique = map_id != out_map_ids[test_index];
            }

            if (unique)
            {
                out_map_ids[count] = map_id;
                count++;
            }
        }
    }

    *in_out_count = count;
}

bool levels_try_and_get_firefight_map(e_map_id map_id, s_level_datum * out_level_datum)
{
#line 1105
    assert_tag_debug_untracked_jul_11_2011(1105, out_level_datum);

    return levels_try_and_get_by_map_id(g_level_globals.firefight_levels, map_id, out_level_datum);
}

char * levels_get_path(e_campaign_id campaign_id, e_map_id map_id, char * path, long maximum_characters)
{
#line 1116
    assert_tag_debug_untracked_jul_11_2011(1116, path!=NULL);
#line 1117
    assert_tag_debug_untracked_jul_11_2011(1117, maximum_characters>0);

    c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
    path[0] = '\0';

    if (map_id == k_main_menu_map_id)
    {
        csstrnzcpy(path, g_level_globals.main_menu.scenario_file, maximum_characters);
    }
    else if (campaign_id != _campaign_id_none)
    {
        levels_find_path(g_level_globals.campaign_levels, map_id, path, maximum_characters);
    }
    else if (!levels_find_path(g_level_globals.multiplayer_levels, map_id, path, maximum_characters))
    {
        levels_find_path(g_level_globals.firefight_levels, map_id, path, maximum_characters);
    }

    return path;
}

bool levels_path_is_on_dvd(char const * path)
{
#line 1149
    assert_tag_debug_untracked_jul_11_2011(1149, path!=NULL);

    bool on_dvd = strstr(path, cache_files_map_directory()) != NULL;
    return on_dvd;
}

bool levels_path_is_dlc(char const * path)
{
#line 1159
    assert_tag_debug_untracked_jul_11_2011(1159, path!=NULL);

    char const * directory_specifier = ":\\";
    return strstr(path, directory_specifier) != NULL && !levels_path_is_on_dvd(path);
}

void levels_open_dlc(char const * path, bool wait_for_load)
{
    bool success = levels_dlc_open(path, wait_for_load);
    if (!success)
    {
        generate_event(_event_warning, "levels: failed to open dlc pack '%s'", path);
    }
}

void levels_close_all_dlc(bool allow_exceptions)
{
    levels_dlc_close_all(allow_exceptions);
}

bool levels_is_dlc_ready(void)
{
    return levels_dlc_is_ready();
}

wchar_t * levels_get_map_name(e_campaign_id campaign_id, e_map_id map_id, wchar_t * out_map_name, unsigned int max_map_name_length)
{
#line 1197
    assert_tag_debug_untracked_jul_11_2011(1197, out_map_name);
#line 1198
    assert_tag_debug_untracked_jul_11_2011(1198, max_map_name_length);

    out_map_name[0] = L'\0';
    if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        if (campaign_id != _campaign_id_none)
        {
            levels_find_map_name(g_level_globals.campaign_levels, map_id, out_map_name, max_map_name_length);
        }
        else if (!levels_find_map_name(g_level_globals.multiplayer_levels, map_id, out_map_name, max_map_name_length))
        {
            levels_find_map_name(g_level_globals.firefight_levels, map_id, out_map_name, max_map_name_length);
        }
    }

    return out_map_name;
}

wchar_t * levels_get_active_session_map_name(wchar_t * map_name_buffer, long maximum_characters)
{
#line 1223
    assert_tag_debug_untracked_jul_11_2011(1223, map_name_buffer!=NULL);
#line 1224
    assert_tag_debug_untracked_jul_11_2011(1224, maximum_characters>0);

    e_campaign_id campaign_id = _campaign_id_none;
    e_map_id map_id = _map_id_none;
    map_name_buffer[0] = L'\0';

    if (user_interface_squad_get_map(&campaign_id, &map_id) && map_id != _map_id_none)
    {
        levels_get_map_name(campaign_id, map_id, map_name_buffer, maximum_characters);
    }

    return map_name_buffer;
}

bool levels_map_id_is_fake(e_map_id map_id)
{
    return map_id == _map_id_use_scenario_path;
}

void levels_add_map_from_scripting(e_map_type map_type, long map_id, char const * path)
{
    s_data_array * level_data_array = NULL;
    if (map_type == _map_type_campaign)
    {
        level_data_array = g_level_globals.campaign_levels;
    }
    else if (map_type == _map_type_multiplayer)
    {
        level_data_array = g_level_globals.multiplayer_levels;
    }
    else if (map_type == _map_type_firefight)
    {
        level_data_array = g_level_globals.firefight_levels;
    }

    if (g_level_globals.need_to_enumerate_dvd)
    {
        if (!g_level_globals.enumeration_in_progress())
        {
            levels_begin_dvd_enumeration();
        }
        while (g_level_globals.enumeration_in_progress())
        {
            main_loop_pregame();
        }
    }

    c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
    bool can_add;
    {
        can_add = true;
        bool already_exists = false;
        s_level_datum existing_level;

        if (map_type == _map_type_campaign)
        {
            already_exists = levels_try_and_get_campaign_map(static_cast<e_map_id>(map_id), &existing_level);
        }
        else if (map_type == _map_type_multiplayer)
        {
            already_exists = levels_try_and_get_multiplayer_map(static_cast<e_map_id>(map_id), &existing_level);
        }
        else
        {
            generate_event(_event_error, "levels_add_map_from_scripting: invalid map type");
        }

        if (already_exists)
        {
            can_add = false;
        }

        if (can_add)
        {
            long datum_index = datum_new(level_data_array);
            if (datum_index != NONE)
            {
                s_level_datum * level_datum = DATUM_GET(level_data_array, s_level_datum, datum_index);
                level_datum->flags.clear();
                level_datum->flags.set(_level_visible_in_ui, true);
                level_datum->flags.set(_level_allows_saved_films, true);
                if (map_type == _map_type_campaign)
                {
                    level_datum->flags.set(_level_is_campaign_bit, true);
                }
                if (map_type == _map_type_multiplayer)
                {
                    level_datum->flags.set(_level_is_multiplayer_bit, true);
                }
                if (map_type == _map_type_firefight)
                {
                    level_datum->flags.set(_level_is_firefight_bit, true);
                }

                level_datum->map_id = static_cast<e_map_id>(map_id);
                usnzprintf(level_datum->name, NUMBEROF(level_datum->name), L"%S", tag_name_strip_path(path));
                ustrnzcpy(level_datum->description, L"This is a fake level!", NUMBEROF(level_datum->description));
                level_datum->presence_context_id = NONE;
                level_datum->sort_order = NONE;
                level_datum->minimum_desired_players = -1;
                level_datum->maximum_desired_players = -1;
                csnzprintf(level_datum->scenario_file, NUMBEROF(level_datum->scenario_file), "%s", path);

                if (map_type == _map_type_campaign)
                {
                    c_data_iterator<s_campaign_datum> campaign_iterator;
                    campaign_iterator.begin(g_level_globals.campaigns);
                    while (campaign_iterator.next())
                    {
                        s_campaign_datum * campaign_datum = campaign_iterator.get_datum();
                        if (campaign_datum->campaign_id == _campaign_id_default)
                        {
                            for (long map_index = 0; map_index < k_maximum_number_of_campaign_maps; map_index++)
                            {
                                if (campaign_datum->map_ids[map_index] == 0 || campaign_datum->map_ids[map_index] == _map_id_none)
                                {
                                    campaign_datum->map_ids[map_index] = static_cast<e_map_id>(map_id);
                                    break;
                                }
                            }
                            break;
                        }
                    }
                }
            }
            else
            {
                generate_event(_event_error, "levels_add_map_from_scripting: failed to add to levels datum array.");
            }
        }
        else
        {
            generate_event(_event_error, "levels_add_map_from_scripting: cannot add level, already another level with same id");
        }
    }
}

void levels_add_campaign_map_from_scripting(long map_id, char const * path)
{
    levels_add_map_from_scripting(_map_type_campaign, map_id, path);
}

void levels_add_fake_campaign_map_from_scripting(char const * path)
{
    levels_add_campaign_map_from_scripting(_map_id_use_scenario_path, path);
}

void levels_add_fake_multiplayer_map_from_scripting(char const * path)
{
    levels_add_map_from_scripting(_map_type_multiplayer, _map_id_use_scenario_path, path);
}

static bool levels_begin_dvd_enumeration(void)
{
    bool success = false;
#line 1538
    assert_tag_debug_untracked_jul_11_2011(1538, !g_level_globals.enumeration_in_progress());

    if (bink_playback_active())
    {
    }
    else
    {
        s_configuration_enumeration_task task;
        task.stage = _dvd_find_files_read_language_stage;
        task.enumeration_data = &g_level_globals.find_files_data;

        g_level_globals.enumeration_task.m_id = async_task_add(
            k_async_priority_important_non_blocking,
            &task,
            k_async_category_saved_games,
            levels_dvd_enumeration_callback,
            &g_level_globals.finished).m_id;

        if (async_task_id_is_valid(g_level_globals.enumeration_task))
        {
            g_level_globals.need_to_enumerate_dvd = false;
            success = true;
        }
    }

    return success;
}

static e_dvd_find_files_stage operator++(e_dvd_find_files_stage & value, int __formal)
{
    e_dvd_find_files_stage previous = value;
    value = static_cast<e_dvd_find_files_stage>(value + 1);
    return previous;
}

static e_async_completion levels_dvd_enumeration_callback(void * work)
{
    s_configuration_enumeration_task * task = static_cast<s_configuration_enumeration_task *>(work);

    switch (task->stage)
    {
        case _dvd_find_files_read_language_stage:
        {
            c_static_string<260> campaign_map_path;
            campaign_map_path.append(cache_files_map_directory());
            campaign_map_path.append("campaign.map");

            c_file_reference campaign_file(campaign_map_path.get_string(), 1);
            if (file_exists(&campaign_file))
            {
                s_cache_file_header header;
                if (file_read(&campaign_file, sizeof(header), false, &header))
                {
                    g_level_globals.disk_language = static_cast<e_language>(
                        ((header.disk_language > 0 ? header.disk_language : 0) < (k_language_count - 1))
                            ? (header.disk_language > 0 ? header.disk_language : 0)
                            : (k_language_count - 1));
                }
                else
                {
                    generate_event(_event_warning, "levels: unable to read campaign.map header.  map manifest will be unavailable.");
                }
            }
            else
            {
                g_level_globals.disk_language = _language_english;
                generate_event(_event_error, "levels: couldn't find campaign.map.  inspection_enabled: defaulting disk_language to english.  the english map manifest will be used.");
            }

            task->stage++;
        }
        break;

        case _dvd_find_files_start_stage:
        {
            char map_info_directory_path[256];
            csnzprintf(map_info_directory_path, NUMBEROF(map_info_directory_path), "%sinfo", cache_files_map_directory());
            s_file_reference directory;
            find_files_start(task->enumeration_data, k_find_files_flag_default, file_reference_create_from_path(&directory, map_info_directory_path, true));

            task->stage++;
        }
        break;

        case _dvd_find_files_next_file_stage:
        {
            s_file_reference file;
            s_file_last_modification_date modification_date;
            if (find_files_next(task->enumeration_data, &file, &modification_date))
            {
                bool found_configuration_file = false;
                char source_directory_path[256];
                char file_extension[256];

                generate_event(_event_message, "levels: processing level file '%s'", file_reference_get_filename(&file, source_directory_path, NUMBEROF(source_directory_path)));

                file_reference_get_name(&file, k_file_name_bit, source_directory_path, NUMBEROF(source_directory_path));
                file_reference_get_name(&file, k_file_extension_bit, file_extension, NUMBEROF(file_extension));

                if (csstricmp(file_extension, "campaign") == 0)
                {
                    levels_process_campaign_configuration_file(&file, source_directory_path, false);
                }
                else if (csstricmp(file_extension, "mapinfo") == 0)
                {
                    levels_process_level_configuration_file(&file, source_directory_path, false);
                }
            }
            else
            {
                find_files_end(task->enumeration_data);
                task->stage++;
            }
        }
        break;

        default:
            break;
    }

    return task->stage == k_dvd_find_files_stage_count ? _async_completion_retry : _async_completion_done;
}

bool level_has_gameplay(s_game_options const * options)
{
    bool has_gameplay = true;
#line 1673
    assert_tag_debug_untracked_jul_11_2011(1673, options);

    return has_gameplay;
}

void levels_remove_campaign_dlc(c_enum<e_campaign_id, char, _campaign_id_none, 4, s_campaign_id_string_resolver> campaign_id)
{
    c_data_iterator<s_campaign_datum> campaign_iterator;
    campaign_iterator.begin(g_level_globals.campaigns);
    while (campaign_iterator.next())
    {
        s_campaign_datum * campaign_datum = campaign_iterator.get_datum();
        if (campaign_datum->flags.test(_campaign_from_dlc_bit) && campaign_datum->campaign_id == static_cast<e_campaign_id>(campaign_id))
        {
            datum_delete(g_level_globals.campaigns, campaign_iterator.get_index());
        }
    }
}

void levels_remove_scenario_dlc(s_static_string<256> const * scenario_path)
{
    c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
    {
        s_data_array * level_data_arrays[3] =
        {
            g_level_globals.campaign_levels,
            g_level_globals.multiplayer_levels,
            g_level_globals.firefight_levels
        };

        for (long array_index = 0; array_index < NUMBEROF(level_data_arrays); array_index++)
        {
            c_data_iterator<s_level_datum> level_iterator;
            level_iterator.begin(level_data_arrays[array_index]);
            while (level_iterator.next())
            {
                s_level_datum * level_datum = level_iterator.get_datum();
                if (level_datum->flags.test(_level_from_dlc_bit) && scenario_path->is_equal(level_datum->scenario_file))
                {
                    cache_files_revoke_and_forbid_map(level_datum->map_id, level_datum->scenario_file);
                    datum_delete(level_data_arrays[array_index], level_iterator.get_index());
                }
            }
        }
    }
}

static void cache_files_revoke_and_forbid_map(long map_id, char const * scenario_path)
{
}

void levels_register_dlc_cache_files(void)
{
    c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
    {
        s_data_array * level_data_arrays[3] =
        {
            g_level_globals.campaign_levels,
            g_level_globals.multiplayer_levels,
            g_level_globals.firefight_levels
        };

        for (long array_index = 0; array_index < NUMBEROF(level_data_arrays); array_index++)
        {
            c_data_iterator<s_level_datum> level_iterator;
            level_iterator.begin(level_data_arrays[array_index]);
            while (level_iterator.next())
            {
                s_level_datum * level_datum = level_iterator.get_datum();
                if (level_datum->flags.test(_level_from_dlc_bit))
                {
                    cache_files_register_dlc_map(level_datum->map_id, level_datum->scenario_file);
                }
            }
        }
    }
}

static void cache_files_register_dlc_map(long map_id, char const * scenario_path)
{
}

static bool levels_try_and_get_by_map_id(s_data_array * data_array, e_map_id map_id, s_level_datum * out_level)
{
    bool success = false;
    if (g_level_globals.initialized && map_id != _map_id_none)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        c_data_iterator<s_level_datum> map_iterator;
        map_iterator.begin(data_array);
        while (map_iterator.next())
        {
            s_level_datum * level_datum = map_iterator.get_datum();
            if (level_datum->map_id == map_id)
            {
                memcpy(out_level, level_datum, sizeof(s_level_datum));
                success = true;
                break;
            }
        }
    }

    return success;
}

static bool levels_find_path(s_data_array * data_array, e_map_id map_id, char * out_path, long maximum_characters)
{
    c_data_iterator<s_level_datum const> level_iterator;
    {
        bool found = false;
        level_iterator.begin(data_array);
        while (level_iterator.next())
        {
            s_level_datum const * level_datum = level_iterator.get_datum();
            if (level_datum->map_id == map_id)
            {
                csstrnzcpy(out_path, level_datum->scenario_file, maximum_characters);
                found = true;
                break;
            }
        }

        return found;
    }
}

static bool levels_find_map_name(s_data_array * data_array, e_map_id map_id, wchar_t * out_map_name, long max_map_name_length)
{
    c_data_iterator<s_level_datum const> level_iterator;
    {
        bool found = false;
        level_iterator.begin(data_array);
        while (level_iterator.next())
        {
            s_level_datum const * level_datum = level_iterator.get_datum();
            if (level_datum->map_id == map_id)
            {
                ustrnzcpy(out_map_name, level_datum->name, max_map_name_length);
                found = true;
                break;
            }
        }

        return found;
    }
}

static void levels_process_level_configuration_file(s_file_reference * file, char const * source_directory_path, bool dlc_content)
{
    char buffer[53804];
    bool must_byte_swap;
    {
        s_blf_chunk_scenario const * scenario_chunk = NULL;
        must_byte_swap = false;

        levels_find_scenario_chunk(file, buffer, &scenario_chunk, &must_byte_swap);
        if (scenario_chunk != NULL)
        {
            levels_add_level(scenario_chunk, must_byte_swap, source_directory_path, dlc_content);
        }
    }
}

static void levels_process_campaign_configuration_file(s_file_reference * file, char const * source_directory_path, bool dlc_content)
{
    s_blf_chunk_campaign const * campaign_chunk = NULL;
    char buffer[6316];
    {
        bool must_byte_swap = false;

        levels_find_campaign_chunk(file, buffer, &campaign_chunk, &must_byte_swap);
        if (campaign_chunk != NULL)
        {
            levels_add_campaign(campaign_chunk, must_byte_swap, source_directory_path, dlc_content);
        }
    }
}

static void levels_add_campaign(s_blf_chunk_campaign const * campaign_data, bool must_byte_swap, char const * source_directory_path, bool dlc_content)
{
    c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
    long datum_index = datum_new(g_level_globals.campaigns);
    if (datum_index != NONE)
    {
        e_language current_language = get_current_language();
        s_campaign_datum * campaign = DATUM_GET(g_level_globals.campaigns, s_campaign_datum, datum_index);
        unsigned long raw_flags = campaign_data->flags.get_unsafe();

        if (must_byte_swap)
        {
            raw_flags = BLF_SWAP_LONG(raw_flags);
        }

        campaign->flags.clear();
        campaign->flags.set(_campaign_from_dlc_bit, dlc_content);
        campaign->flags.set(_campaign_unlockable_bit, TEST_BIT(raw_flags, _campaign_unlockable_bit));

        if (must_byte_swap)
        {
            e_byte_order source_byte_order = byte_swap_get_runtime_byte_order() == _byte_order_big_endian ? _byte_order_little_endian : _byte_order_big_endian;
            campaign->campaign_id = static_cast<e_campaign_id>(BLF_SWAP_LONG(campaign_data->campaign_id));

            ustrnzcpy(campaign->name, campaign_data->name[current_language], NUMBEROF(campaign->name));
            unicode_byte_swap_wchar_string(campaign->name, NUMBEROF(campaign->name), source_byte_order);

            ustrnzcpy(campaign->description, campaign_data->description[current_language], NUMBEROF(campaign->description));
            unicode_byte_swap_wchar_string(campaign->description, NUMBEROF(campaign->description), source_byte_order);

            for (long map_index = 0; map_index < k_maximum_number_of_campaign_maps; map_index++)
            {
                campaign->map_ids[map_index] = static_cast<e_map_id>(BLF_SWAP_LONG(campaign_data->scenarios[map_index]));
            }
        }
        else
        {
            campaign->campaign_id = campaign_data->campaign_id;

            ustrnzcpy(campaign->name, campaign_data->name[current_language], NUMBEROF(campaign->name));
            ustrnzcpy(campaign->description, campaign_data->description[current_language], NUMBEROF(campaign->description));

            memset(campaign->map_ids, _map_id_none, sizeof(campaign->map_ids));

            for (long map_index = 0; map_index < k_maximum_number_of_campaign_maps; map_index++)
            {
                campaign->map_ids[map_index] = campaign_data->scenarios[map_index];
            }
        }

        generate_event(_event_message, "levels: added campaign '%S'", campaign->name);
    }
    else
    {
        generate_event(_event_warning, "levels: unable to add campaign '%S', maximum number of campaigns already loaded!", campaign_data->name[0]);
    }
}

static s_level_datum const * levels_add_level(s_blf_chunk_scenario const * level_data, bool must_byte_swap, char const * source_directory_path, bool dlc_content)
{
    c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
    e_language current_language = get_current_language();
    s_level_datum * level_datum = NULL;
    unsigned long raw_flags = level_data->flags.get_unsafe();

    if (must_byte_swap)
    {
        raw_flags = BLF_SWAP_LONG(raw_flags);
    }

    if (TEST_BIT(raw_flags, _level_is_main_menu_bit))
    {
        level_datum = &g_level_globals.main_menu;
    }
    else if (TEST_BIT(raw_flags, _level_is_campaign_bit) || TEST_BIT(raw_flags, _level_is_multiplayer_bit) || TEST_BIT(raw_flags, _level_is_firefight_bit))
    {
        s_data_array * level_data_array = NULL;
        if (TEST_BIT(raw_flags, _level_is_campaign_bit))
        {
            level_data_array = g_level_globals.campaign_levels;
        }
        else if (TEST_BIT(raw_flags, _level_is_multiplayer_bit))
        {
            level_data_array = g_level_globals.multiplayer_levels;
        }
        else if (TEST_BIT(raw_flags, _level_is_firefight_bit))
        {
            level_data_array = g_level_globals.firefight_levels;
        }
        else
        {
#line 2001
            halt_tag_debug_untracked_jul_11_2011(2001, "unreachable");
        }

        long datum_index = datum_new(level_data_array);
        if (datum_index != NONE)
        {
            level_datum = DATUM_GET(level_data_array, s_level_datum, datum_index);
        }
        else
        {
            generate_event(_event_warning, "levels: unable to add level '%S', maximum levels of this type already enumerated", level_data->name[0]);
        }
    }
    else
    {
        generate_event(_event_warning, "levels: unable to add level '%S', unknown scenario type", level_data->name[0]);
    }

    if (level_datum != NULL)
    {
        level_datum->flags.clear();
        level_datum->flags.set(_level_from_dlc_bit, dlc_content);
        level_datum->flags.set(_level_unlockable_bit, TEST_BIT(raw_flags, _level_unlockable_bit));
        level_datum->flags.set(_level_visible_in_ui, TEST_BIT(raw_flags, _level_visible_in_ui));
        level_datum->flags.set(_level_allows_saved_films, TEST_BIT(raw_flags, _level_allows_saved_films));
        level_datum->flags.set(_level_is_survival_bit, TEST_BIT(raw_flags, _level_is_survival_bit));

        if (TEST_BIT(raw_flags, _level_is_main_menu_bit))
        {
            level_datum->flags.set(_level_is_main_menu_bit, true);
        }
        else if (TEST_BIT(raw_flags, _level_is_campaign_bit))
        {
            level_datum->flags.set(_level_is_campaign_bit, true);
        }
        else if (TEST_BIT(raw_flags, _level_is_multiplayer_bit))
        {
            level_datum->flags.set(_level_is_multiplayer_bit, true);
        }
        else if (TEST_BIT(raw_flags, _level_is_firefight_bit))
        {
            level_datum->flags.set(_level_is_firefight_bit, true);
        }

        if (TEST_BIT(raw_flags, _level_in_dlc_directory_bit))
        {
            level_datum->flags.set(_level_in_dlc_directory_bit, true);
        }
        else if (TEST_BIT(raw_flags, _level_in_test_directory_bit))
        {
            level_datum->flags.set(_level_in_test_directory_bit, true);
        }
        else if (TEST_BIT(raw_flags, _level_in_temp_directory_bit))
        {
            level_datum->flags.set(_level_in_temp_directory_bit, true);
        }

        if (must_byte_swap)
        {
            e_byte_order source_byte_order = byte_swap_get_runtime_byte_order() == _byte_order_big_endian ? _byte_order_little_endian : _byte_order_big_endian;
            level_datum->map_id = static_cast<e_map_id>(BLF_SWAP_LONG(level_data->map_id));

            ustrnzcpy(level_datum->name, level_data->name[current_language], NUMBEROF(level_datum->name));
            unicode_byte_swap_wchar_string(level_datum->name, NUMBEROF(level_datum->name), source_byte_order);

            ustrnzcpy(level_datum->description, level_data->description[current_language], NUMBEROF(level_datum->description));
            unicode_byte_swap_wchar_string(level_datum->description, NUMBEROF(level_datum->description), source_byte_order);

            level_datum->presence_context_id = static_cast<long>(BLF_SWAP_LONG(level_data->presence_context_id));
            level_datum->sort_order = static_cast<long>(BLF_SWAP_LONG(level_data->sort_order));
            level_datum->minimum_desired_players = level_data->mp_minimum_desired_players;
            level_datum->maximum_desired_players = level_data->mp_maximum_desired_players;
            csstrnzcpy(reinterpret_cast<char *>(level_datum->m_data_45C), level_data->build_string, k_maximum_map_build_string_length);

            for (long game_engine_index = 0; game_engine_index < k_maximum_map_teams_count; game_engine_index++)
            {
                level_datum->maximum_teams[game_engine_index] = level_data->maximum_teams[game_engine_index];
            }

            for (long chunk_index = 0; chunk_index < c_big_flags_typed_no_init<long, 2048>::k_flag_chunk_count; chunk_index++)
            {
                unsigned long chunk_bits = level_data->multiplayer_object_types.get_bits_direct()[chunk_index];
                level_datum->multiplayer_object_types.get_writeable_bits_direct()[chunk_index] = BLF_SWAP_LONG(chunk_bits);
            }
        }
        else
        {
            level_datum->map_id = level_data->map_id;

            ustrnzcpy(level_datum->name, level_data->name[current_language], NUMBEROF(level_datum->name));
            ustrnzcpy(level_datum->description, level_data->description[current_language], NUMBEROF(level_datum->description));

            level_datum->presence_context_id = level_data->presence_context_id;
            level_datum->sort_order = level_data->sort_order;
            level_datum->minimum_desired_players = level_data->mp_minimum_desired_players;
            level_datum->maximum_desired_players = level_data->mp_maximum_desired_players;
            csstrnzcpy(reinterpret_cast<char *>(level_datum->m_data_45C), level_data->build_string, k_maximum_map_build_string_length);

            for (long game_engine_index = 0; game_engine_index < k_maximum_map_teams_count; game_engine_index++)
            {
                level_datum->maximum_teams[game_engine_index] = level_data->maximum_teams[game_engine_index];
            }

            for (long chunk_index = 0; chunk_index < c_big_flags_typed_no_init<long, 2048>::k_flag_chunk_count; chunk_index++)
            {
                level_datum->multiplayer_object_types.get_writeable_bits_direct()[chunk_index] = level_data->multiplayer_object_types.get_bits_direct()[chunk_index];
            }
        }

        if (level_datum->flags.test(_level_is_campaign_bit))
        {
            long insertion_datum_index = datum_new(g_level_globals.campaign_insertions);
            if (insertion_datum_index != NONE)
            {
                s_level_insertion_datum * insertion = DATUM_GET(g_level_globals.campaign_insertions, s_level_insertion_datum, insertion_datum_index);
                short insertion_point_count = 0;

                for (short insertion_point_index = 0; insertion_point_index < k_maximum_campaign_insertion_points; insertion_point_index++)
                {
                    s_scenario_insertion_point const * insertion_point = &level_data->insertion_points[insertion_point_index];
                    if (insertion_point->valid)
                    {
                        if (must_byte_swap)
                        {
                            e_byte_order source_byte_order = byte_swap_get_runtime_byte_order() == _byte_order_big_endian ? _byte_order_little_endian : _byte_order_big_endian;
                            wchar_t * name = insertion->names[insertion_point_index];
                            wchar_t * description = insertion->descriptions[insertion_point_index];

                            ustrnzcpy(name, insertion_point->name[current_language], NUMBEROF(insertion->names[insertion_point_index]));
                            unicode_byte_swap_wchar_string(name, NUMBEROF(insertion->names[insertion_point_index]), source_byte_order);

                            ustrnzcpy(description, insertion_point->description[current_language], NUMBEROF(insertion->descriptions[insertion_point_index]));
                            unicode_byte_swap_wchar_string(description, NUMBEROF(insertion->descriptions[insertion_point_index]), source_byte_order);
                        }
                        else
                        {
                            ustrnzcpy(insertion->names[insertion_point_index], insertion_point->name[current_language], NUMBEROF(insertion->names[insertion_point_index]));
                            ustrnzcpy(insertion->descriptions[insertion_point_index], insertion_point->description[current_language], NUMBEROF(insertion->descriptions[insertion_point_index]));
                        }

                        csstrnzcpy(reinterpret_cast<char (*)[128]>(insertion->m_data_F08)[insertion_point_index], insertion_point->zone_set_name, k_maximum_campaign_insertion_zone_set_length);
                        insertion->flags[insertion_point_index] = *reinterpret_cast<c_flags_no_init<e_level_insertion_flag, unsigned char, k_level_insertion_flag_count> const *>(&insertion_point->flags);
                        insertion_point_count++;
                    }
                }

                *reinterpret_cast<e_map_id *>(insertion->m_data_004) = level_datum->map_id;
                insertion->insertion_point_count = insertion_point_count;
            }
        }

        if (dlc_content)
        {
            csnzprintf(level_datum->scenario_file, NUMBEROF(level_datum->scenario_file), "%s\\%s", source_directory_path, level_data->scenario_file);
            csnzprintf(level_datum->image_file_base, NUMBEROF(level_datum->image_file_base), "%s\\%s", source_directory_path, level_data->image_file_base);

            e_level_device_location device_location = _level_device_location_dvd;
            c_static_string<256> root_name;
            root_name.set_bounded(source_directory_path, strcspn(source_directory_path, ":"));
            unsigned long volume_device_type;
            unsigned long query_result = XContentQueryVolumeDeviceType(root_name, &volume_device_type, NULL);
            if (query_result == 0)
            {
                switch (volume_device_type)
                {
                    case XCONTENTDEVICETYPE_HDD:
                        device_location = _level_device_location_hdd;
                        break;
                    default:
                        device_location = _level_device_location_dvd;
                        break;
                }
            }
            level_datum->device_location = static_cast<char>(device_location);
        }
        else
        {
            level_datum->device_location = static_cast<char>(levels_get_media_relative_device_location());

            char const * directory_prefix;
            {
                char const * scenario_filename = strrchr(level_data->scenario_file, '\\') != NULL ? strrchr(level_data->scenario_file, '\\') + 1 : level_data->scenario_file;
                if (level_datum->flags.test(_level_in_dlc_directory_bit))
                {
                    directory_prefix = "levels\\dlc";
                }
                else if (level_datum->flags.test(_level_in_test_directory_bit))
                {
                    directory_prefix = "levels\\test";
                }
                else if (level_datum->flags.test(_level_in_temp_directory_bit))
                {
                    directory_prefix = "levels\\temp";
                }
                else if (level_datum->flags.test(_level_is_main_menu_bit))
                {
                    directory_prefix = "levels\\ui";
                }
                else if (level_datum->flags.test(_level_is_campaign_bit))
                {
                    directory_prefix = "levels\\solo";
                }
                else if (level_datum->flags.test(_level_is_multiplayer_bit))
                {
                    directory_prefix = "levels\\multi";
                }
                else if (level_datum->flags.test(_level_is_firefight_bit))
                {
                    directory_prefix = "levels\\firefight";
                }
                else
                {
                    directory_prefix = "???";
                }

                csnzprintf(level_datum->scenario_file, NUMBEROF(level_datum->scenario_file), "%s\\%s\\%s", directory_prefix, level_data->scenario_file, scenario_filename);
                csnzprintf(level_datum->image_file_base, NUMBEROF(level_datum->image_file_base), "%simages\\%s", cache_files_map_directory(), level_data->image_file_base);
            }
        }
    }

    return level_datum;
}

e_level_device_location levels_get_media_relative_device_location(void)
{
    return shell_running_off_hdd() ? _level_device_location_hdd : _level_device_location_dvd;
}

e_level_device_location levels_get_device_location(char const * path)
{
    e_level_device_location result = _level_device_location_dvd;
    if (levels_path_is_on_dvd(path))
    {
        result = levels_get_media_relative_device_location();
    }
    else if (g_level_globals.initialized)
    {
        c_critical_section_scope levels_scope_lock(g_omaha_critical_sections[_critical_section_levels]);
        {
            s_data_array * level_data_arrays[3] =
            {
                g_level_globals.campaign_levels,
                g_level_globals.multiplayer_levels,
                g_level_globals.firefight_levels
            };

            for (long array_index = 0; array_index < NUMBEROF(level_data_arrays); array_index++)
            {
                c_data_iterator<s_level_datum> level_iterator;
                level_iterator.begin(level_data_arrays[array_index]);
                while (level_iterator.next())
                {
                    s_level_datum * level_datum = level_iterator.get_datum();
                    if (ascii_stristr(path, level_datum->scenario_file) == 0)
                    {
                        result = static_cast<e_level_device_location>(level_datum->device_location);
                    }
                }
            }
        }
    }

    return result;
}
