/* ---------- headers */

#include "omaha\cache\cache_files_windows.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\tag_files.h"
#include "omaha\tag_files\tag_groups.h"

#include <limits.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\cache_files_windows.cpp"

/* ---------- constants */

enum
{
    CACHE_FILE_PAGE_SIZE = 4096,
};

long const k_cache_file_ui_maximum_size = 105 * 1024 * 1024;
long const k_cache_file_multiplayer_shared_maximum_size = 384 * 1024 * 1024;
long const k_cache_file_single_player_shared_maximum_size = 670 * 1024 * 1024;
long const k_cache_file_multiplayer_maximum_size = 148 * 1024 * 1024;
long const k_cache_file_single_player_maximum_size = 430 * 1024 * 1024;

/* ---------- definitions */

/* ---------- prototypes */

static void canonicalize_map_path(char const * source, c_static_string<256> * out_destination);
static void copy_and_strip_suffix(char const * source, c_static_string<256> * destination);

/* ---------- globals */

char const * k_shared_file_type_names[k_number_of_shared_file_types] =
{
    "mainmenu",
    "shared",
    "campaign",
};

/* ---------- public code */

bool cache_file_map_should_open_directly(char const * map_name)
{
    return false;
}

long cache_file_round_up_read_size(long size)
{
    long result = size;
    if (tag_files_support_async_data())
    {
        if ((size & (CACHE_FILE_PAGE_SIZE - 1)) != 0)
        {
            result = (size | (CACHE_FILE_PAGE_SIZE - 1)) + 1;
        }
    }
    return result;
}

c_static_string<256> cache_file_get_canonical_path(char const * scenario_path)
{
    c_static_string<256> canonical_path;
    canonicalize_map_path(scenario_path, &canonical_path);
    return canonical_path;
}

long cache_file_get_maximum_size(e_scenario_type scenario_type)
{
    long maximum_size = 0;
    switch (scenario_type)
    {
    case _scenario_type_multiplayer:
        maximum_size = k_cache_file_multiplayer_maximum_size;
        break;

    case _scenario_type_solo:
        maximum_size = k_cache_file_single_player_maximum_size;
        break;

    case _scenario_type_main_menu:
        maximum_size = k_cache_file_ui_maximum_size;
        break;

    case _scenario_type_multiplayer_shared:
        maximum_size = k_cache_file_multiplayer_shared_maximum_size;
        break;

    case _scenario_type_single_player_shared:
        maximum_size = k_cache_file_single_player_shared_maximum_size;
        break;

    case k_scenario_type_none:
        maximum_size = cache_file_get_absolute_maximum_size();
        break;

    default:
#line 5208
        halt_tag_debug_untracked_jul_11_2011(5208, "halt()");
        break;
    }

    return maximum_size;
}

long cache_file_get_absolute_maximum_size(void)
{
    return LONG_MAX;
}

unsigned long cache_files_get_estimated_dvd_speed(void)
{
    return 4;
}

char const * cache_file_shared_get_file_name(e_cache_file_shared_file_type shared_file_type)
{
#line 5230
    assert_tag_debug_untracked_jul_11_2011(5230, VALID_INDEX(shared_file_type, k_number_of_shared_file_types));
    return k_shared_file_type_names[shared_file_type];
}

c_static_string<256> cache_file_shared_get_file_path(e_cache_file_shared_file_type shared_file_type)
{
#line 5238
    assert_tag_debug_untracked_jul_11_2011(5238, VALID_INDEX(shared_file_type, k_number_of_shared_file_types));

    char const * shared_file_name = cache_file_shared_get_file_name(shared_file_type);
    return cache_file_get_path(shared_file_name);
}

/* ---------- private code */

static void canonicalize_map_path(char const * source, c_static_string<256> * out_destination)
{
    char const * stripped_source = tag_name_strip_path(source);
    c_static_string<256> temp_string;
    copy_and_strip_suffix(stripped_source, &temp_string);
    out_destination->print("d:\\maps\\%s.map", temp_string.get_string());
}

static void copy_and_strip_suffix(char const * source, c_static_string<256> * destination)
{
    char const * source_end = find_string_end(source, ".");
    destination->set_bounded(source, static_cast<long>(source_end - source));
    csstrnlwr(destination->get_buffer(), NUMBEROF(destination->get_buffer()));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
