#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_locations.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_group_locations.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * k_tag_group_location_paths[] =
{
    "rasterizer\\",
    "shaders\\",
};

/* ---------- public code */

char const * tag_group_location_get_tag_path(e_tag_group_location location)
{
    assert_tag_debug_untracked_jul_11_2011(23, VALID_INDEX(location, NUMBEROF(k_tag_group_location_paths)));
    return k_tag_group_location_paths[location];
}

bool tag_path_is_valid_for_location(e_tag_group_location location, char const * tag_path)
{
    assert_tag_debug_untracked_jul_11_2011(32, VALID_INDEX(location, NUMBEROF(k_tag_group_location_paths)));
    char const * location_path = tag_group_location_get_tag_path(location);
    unsigned int location_path_length = strlen(location_path);
    bool matches = ascii_strnicmp(tag_path, location_path, location_path_length) == 0;
    return matches;
}

/* ---------- private code */
